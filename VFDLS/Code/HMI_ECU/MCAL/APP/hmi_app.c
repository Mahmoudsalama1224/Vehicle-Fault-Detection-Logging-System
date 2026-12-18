#include <avr/io.h>
#include <avr/interrupt.h>
#include "std_types.h"
#include "hmi_config.h"
#include "vfdls_protocol.h"
#include "lcd.h"
#include "keypad.h"
#include "uart.h"
#include "timer.h"
#include "hmi_app.h"

#define HMI_LINE_BUFFER_SIZE 24U
#define HMI_DTC_WINDOW_ROWS 3U

typedef struct
{
    uint8 type;
    uint8 length;
    uint8 payload[FRAME_MAX_PAYLOAD];
} HMI_FrameType;

typedef enum
{
    HMI_RESULT_OK,
    HMI_RESULT_NO_RESPONSE,
    HMI_RESULT_NOT_ACTIVE
} HMI_ResultType;

static volatile uint32 g_milliseconds = 0UL;

static void HMI_tickCallback(void)
{
    g_milliseconds++;
}

static uint32 HMI_millis(void)
{
    uint32 value;
    uint8 sreg = SREG;

    cli();
    value = g_milliseconds;
    SREG = sreg;
    return value;
}

static void HMI_delayMs(uint32 duration_ms)
{
    uint32 start = HMI_millis();

    while ((HMI_millis() - start) < duration_ms)
    {
    }
}

static void HMI_showScreen(const char *line0, const char *line1, const char *line2, const char *line3)
{
    LCD_displayLine(0U, line0);
    LCD_displayLine(1U, line1);
    LCD_displayLine(2U, line2);
    LCD_displayLine(3U, line3);
}

static uint8 HMI_waitKey(void)
{
    uint8 key;

    do
    {
        key = KEYPAD_getKey();
    } while (key == KEYPAD_NO_KEY);

    return key;
}

static void HMI_buildLine(char *buffer, const char *prefix, uint16 value, const char *suffix)
{
    char digits[5];
    uint8 index = 0U;
    uint8 digit_count = 0U;

    while (*prefix != '\0')
    {
        buffer[index++] = *prefix++;
    }

    if (value == 0U)
    {
        digits[digit_count++] = '0';
    }
    else
    {
        while ((value > 0U) && (digit_count < 5U))
        {
            digits[digit_count++] = (char)('0' + (value % 10U));
            value = (uint16)(value / 10U);
        }
    }

    while (digit_count > 0U)
    {
        buffer[index++] = digits[--digit_count];
    }

    while (*suffix != '\0')
    {
        buffer[index++] = *suffix++;
    }

    buffer[index] = '\0';
}

static uint8 HMI_receiveFrame(HMI_FrameType *frame, uint32 timeout_ms)
{
    uint32 start = HMI_millis();
    uint8 state = 0U;
    uint8 index = 0U;
    uint8 checksum = 0U;
    uint8 byte = 0U;
    UART_RxStatusType status;

    while ((HMI_millis() - start) < timeout_ms)
    {
        status = UART_receiveByteNonBlocking(&byte);

        if (status == UART_RX_NONE)
        {
            continue;
        }

        if (status == UART_RX_ERROR)
        {
            state = 0U;
            continue;
        }

        switch (state)
        {
        case 0U:
            if (byte == FRAME_HEADER)
            {
                checksum = 0U;
                state = 1U;
            }
            break;

        case 1U:
            frame->type = byte;
            checksum ^= byte;
            state = 2U;
            break;

        case 2U:
            if (byte > FRAME_MAX_PAYLOAD)
            {
                state = 0U;
            }
            else
            {
                frame->length = byte;
                checksum ^= byte;
                index = 0U;
                state = (byte == 0U) ? 4U : 3U;
            }
            break;

        case 3U:
            frame->payload[index] = byte;
            index++;
            checksum ^= byte;
            if (index >= frame->length)
            {
                state = 4U;
            }
            break;

        default:
            if (byte == checksum)
            {
                return 1U;
            }
            state = 0U;
            break;
        }
    }

    return 0U;
}

static uint8 HMI_transaction(uint8 command, HMI_FrameType *response)
{
    uint8 attempt;

    for (attempt = 0U; attempt <= HMI_RETRY_COUNT; attempt++)
    {
        UART_flushReceiver();
        UART_sendByte(command);
        if (HMI_receiveFrame(response, HMI_RESPONSE_TIMEOUT_MS) != 0U)
        {
            return 1U;
        }
    }

    return 0U;
}

static HMI_ResultType HMI_requestValues(HMI_FrameType *response)
{
    if (HMI_transaction(CMD_SEND_LIVE_VALUES, response) == 0U)
    {
        return HMI_RESULT_NO_RESPONSE;
    }

    if (response->type == RESP_NOT_ACTIVE)
    {
        return HMI_RESULT_NOT_ACTIVE;
    }

    if ((response->type == RESP_LIVE_VALUES) && (response->length == LIVE_VALUES_PAYLOAD_LEN))
    {
        return HMI_RESULT_OK;
    }

    return HMI_RESULT_NO_RESPONSE;
}

static void HMI_showFailure(HMI_ResultType result)
{
    if (result == HMI_RESULT_NOT_ACTIVE)
    {
        HMI_showScreen("Not Active!", "Press 1 first", "", "");
    }
    else
    {
        HMI_showScreen("Control ECU", "No Response", "", "");
    }
}

static void HMI_showMainMenu(void)
{
    HMI_showScreen("1.Start Oper.", "2.Display Values", "3.Retrieve Flts", "4.Stop Monitor");
}

static void HMI_drawValues(const HMI_FrameType *frame)
{
    char line[HMI_LINE_BUFFER_SIZE];
    uint16 distance;

    distance = (uint16)(((uint16)frame->payload[LIVE_IDX_DISTANCE_HIGH] << 8) | frame->payload[LIVE_IDX_DISTANCE_LOW]);

    HMI_buildLine(line, "Temp: ", frame->payload[LIVE_IDX_TEMPERATURE], " C");
    LCD_displayLine(0U, line);
    HMI_buildLine(line, "Distance: ", distance, " cm");
    LCD_displayLine(1U, line);
    LCD_displayLine(2U, (frame->payload[LIVE_IDX_WINDOW1] == WINDOW_OPEN) ? "Win1: Open" : "Win1: Closed");
    LCD_displayLine(3U, (frame->payload[LIVE_IDX_WINDOW2] == WINDOW_OPEN) ? "Win2: Open" : "Win2: Closed");
}

static const char *HMI_dtcText(uint8 dtc_id)
{
    switch (dtc_id)
    {
    case DTC_P001_ID:
        return "P001:TooClose";
    case DTC_P002_ID:
        return "P002:Overheat";
    default:
        return "Unknown DTC";
    }
}

static void HMI_startOperation(void)
{
    HMI_FrameType response;

    if ((HMI_transaction(CMD_START_MONITORING, &response) != 0U) && (response.type == RESP_ACK))
    {
        HMI_showScreen("Operation", "Started!", "Monitoring", "Active...");
        HMI_delayMs(HMI_SCREEN_TIME_MS);
    }
    else
    {
        HMI_showFailure(HMI_RESULT_NO_RESPONSE);
        HMI_delayMs(HMI_MESSAGE_TIME_MS);
    }
}

static void HMI_displayValues(void)
{
    HMI_FrameType response;
    HMI_ResultType result;
    uint32 start;
    uint32 last_request = 0UL;
    uint8 first_request;
    uint8 again = 1U;

    while (again != 0U)
    {
        start = HMI_millis();
        first_request = 1U;

        while ((HMI_millis() - start) < HMI_SCREEN_TIME_MS)
        {
            if ((first_request != 0U) || ((HMI_millis() - last_request) >= HMI_VALUES_REFRESH_MS))
            {
                first_request = 0U;
                last_request = HMI_millis();
                result = HMI_requestValues(&response);

                if (result != HMI_RESULT_OK)
                {
                    HMI_showFailure(result);
                    HMI_delayMs(HMI_MESSAGE_TIME_MS);
                    return;
                }
                HMI_drawValues(&response);
            }
        }

        HMI_showScreen("Display again?", "Press 2 = YES", "Other key=MENU", "");
        again = (HMI_waitKey() == '2') ? 1U : 0U;
    }
}

static void HMI_retrieveFaults(void)
{
    HMI_FrameType response;
    const char *entries[FRAME_MAX_PAYLOAD + 2U];
    uint8 total;
    uint8 index;
    uint8 row;
    uint8 max_first;
    uint8 first_visible;
    uint8 last_drawn;
    uint32 start;
    uint32 step;
    uint8 again = 1U;

    while (again != 0U)
    {
        if ((HMI_transaction(CMD_SEND_LOGGED_FAULTS, &response) == 0U) || (response.type != RESP_LOGGED_FAULTS))
        {
            HMI_showFailure(HMI_RESULT_NO_RESPONSE);
            HMI_delayMs(HMI_MESSAGE_TIME_MS);
            return;
        }

        total = 0U;
        for (index = 0U; index < response.length; index++)
        {
            entries[total] = HMI_dtcText(response.payload[index]);
            total++;
        }
        if (total == 0U)
        {
            entries[total] = "No faults logged";
            total++;
        }
        entries[total] = "--End of List--";
        total++;

        max_first = (total > HMI_DTC_WINDOW_ROWS) ? (uint8)(total - HMI_DTC_WINDOW_ROWS) : 0U;
        last_drawn = 0xFFU;
        start = HMI_millis();

        while ((HMI_millis() - start) < HMI_SCREEN_TIME_MS)
        {
            step = (HMI_millis() - start) / HMI_FAULT_SCROLL_MS;
            first_visible = (step > max_first) ? max_first : (uint8)step;

            if (first_visible != last_drawn)
            {
                last_drawn = first_visible;
                LCD_displayLine(0U, "Logged Faults:");
                for (row = 0U; row < HMI_DTC_WINDOW_ROWS; row++)
                {
                    if ((uint8)(first_visible + row) < total)
                    {
                        LCD_displayLine((uint8)(row + 1U), entries[first_visible + row]);
                    }
                    else
                    {
                        LCD_displayLine((uint8)(row + 1U), "");
                    }
                }
            }
        }

        HMI_showScreen("Display again?", "Press 3 = YES", "Other key=MENU", "");
        again = (HMI_waitKey() == '3') ? 1U : 0U;
    }
}

static void HMI_stopMonitoring(void)
{
    HMI_FrameType response;

    if ((HMI_transaction(CMD_STOP_MONITORING, &response) != 0U) && (response.type == RESP_ACK))
    {
        HMI_showScreen("System", "Monitoring", "Stopped!", "Back to Menu...");
        HMI_delayMs(HMI_SCREEN_TIME_MS);
    }
    else
    {
        HMI_showFailure(HMI_RESULT_NO_RESPONSE);
        HMI_delayMs(HMI_MESSAGE_TIME_MS);
    }
}

void HMI_init(void)
{
    static const UART_ConfigType uart_config = {
        .bit_data = UART_8_BIT_DATA,
        .parity = UART_PARITY_DISABLED,
        .stop_bit = UART_1_STOP_BIT,
        .baud_rate = HMI_UART_BAUD_RATE};

    static const Timer_ConfigType timer_config = {
        .timer_InitialValue = 0U,
        .timer_compare_MatchValue = (uint16)HMI_TICK_MATCH,
        .timer_ID = TIMER1_ID,
        .timer_clock = TIMER_F_CPU_64,
        .timer_mode = TIMER_COMPARE_MODE};

    LCD_init();
    KEYPAD_init();
    UART_init(&uart_config);
    Timer_setCallBack(HMI_tickCallback, TIMER1_ID);
    Timer_init(&timer_config);
    sei();
}

void HMI_run(void)
{
    uint8 key;

    for (;;)
    {
        HMI_showMainMenu();

        do
        {
            key = HMI_waitKey();
        } while ((key < '1') || (key > '4'));

        switch (key)
        {
        case '1':
            HMI_startOperation();
            break;
        case '2':
            HMI_displayValues();
            break;
        case '3':
            HMI_retrieveFaults();
            break;
        default:
            HMI_stopMonitoring();
            break;
        }
    }
}
