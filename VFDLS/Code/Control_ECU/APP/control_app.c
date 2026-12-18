#include <avr/io.h>
#include <avr/interrupt.h>
#include "std_types.h"
#include "control_config.h"
#include "vfdls_protocol.h"
#include "gpio.h"
#include "uart.h"
#include "adc.h"
#include "twi.h"
#include "pwm.h"
#include "dc_motor.h"
#include "lm35.h"
#include "ultrasonic.h"
#include "dtc_log.h"
#include "control_app.h"

#if (DTC_LOG_MAX_ENTRIES > FRAME_MAX_PAYLOAD)
#error "DTC_LOG_MAX_ENTRIES must not exceed FRAME_MAX_PAYLOAD"
#endif

#define WINDOW_COUNT 2U

static const uint8 g_openPort[WINDOW_COUNT] = {CTRL_BTN_W1_OPEN_PORT_ID, CTRL_BTN_W2_OPEN_PORT_ID};
static const uint8 g_openPin[WINDOW_COUNT] = {CTRL_BTN_W1_OPEN_PIN_ID, CTRL_BTN_W2_OPEN_PIN_ID};
static const uint8 g_closePort[WINDOW_COUNT] = {CTRL_BTN_W1_CLOSE_PORT_ID, CTRL_BTN_W2_CLOSE_PORT_ID};
static const uint8 g_closePin[WINDOW_COUNT] = {CTRL_BTN_W1_CLOSE_PIN_ID, CTRL_BTN_W2_CLOSE_PIN_ID};

static uint8 g_monitoring = 0U;
static uint8 g_temperature = 0U;
static uint16 g_distance = ULTRASONIC_MAX_DISTANCE_CM;
static uint8 g_windowState[WINDOW_COUNT] = {WINDOW_CLOSED, WINDOW_CLOSED};
static uint8 g_temperatureFaultSamples = 0U;
static uint8 g_distanceFaultSamples = 0U;

static void CONTROL_sendFrame(uint8 type, const uint8 *payload, uint8 length)
{
    uint8 index;
    uint8 checksum = (uint8)(type ^ length);

    UART_sendByte(FRAME_HEADER);
    UART_sendByte(type);
    UART_sendByte(length);

    for (index = 0U; index < length; index++)
    {
        UART_sendByte(payload[index]);
        checksum ^= payload[index];
    }

    UART_sendByte(checksum);
}

static void CONTROL_stopWindows(void)
{
    uint8 index;

    for (index = 0U; index < WINDOW_COUNT; index++)
    {
        DcMotor_Rotate((DcMotor_ID)index, DC_MOTOR_STOP);
    }
}

static uint8 CONTROL_readSensors(void)
{
    uint16 newDistance;

    g_temperature = LM35_getTemperature();
    newDistance = Ultrasonic_readDistance();

    if (newDistance == ULTRASONIC_INVALID_DISTANCE)
    {
        return 0U;
    }

    g_distance = newDistance;
    return 1U;
}

static void CONTROL_processWindows(void)
{
    uint8 index;
    uint8 open_pressed;
    uint8 close_pressed;

    for (index = 0U; index < WINDOW_COUNT; index++)
    {
        open_pressed = (GPIO_readPin(g_openPort[index], g_openPin[index]) == LOGIC_LOW) ? 1U : 0U;
        close_pressed = (GPIO_readPin(g_closePort[index], g_closePin[index]) == LOGIC_LOW) ? 1U : 0U;

        if ((open_pressed != 0U) && (close_pressed == 0U))
        {
            DcMotor_Rotate((DcMotor_ID)index, DC_MOTOR_CW);
            g_windowState[index] = WINDOW_OPEN;
        }
        else if ((close_pressed != 0U) && (open_pressed == 0U))
        {
            DcMotor_Rotate((DcMotor_ID)index, DC_MOTOR_ACW);
            g_windowState[index] = WINDOW_CLOSED;
        }
        else
        {
            DcMotor_Rotate((DcMotor_ID)index, DC_MOTOR_STOP);
        }
    }
}

static void CONTROL_processFaults(void)
{
    if (g_distance < DISTANCE_FAULT_THRESHOLD_CM)
    {
        if (g_distanceFaultSamples < FAULT_CONFIRM_SAMPLES)
        {
            g_distanceFaultSamples++;
        }
    }
    else
    {
        g_distanceFaultSamples = 0U;
    }

    if (g_temperature > TEMPERATURE_FAULT_THRESHOLD_C)
    {
        if (g_temperatureFaultSamples < FAULT_CONFIRM_SAMPLES)
        {
            g_temperatureFaultSamples++;
        }
    }
    else
    {
        g_temperatureFaultSamples = 0U;
    }

    if (g_distanceFaultSamples >= FAULT_CONFIRM_SAMPLES)
    {
        (void)DTC_Log_logOnce(DTC_P001_ID);
    }

    if (g_temperatureFaultSamples >= FAULT_CONFIRM_SAMPLES)
    {
        (void)DTC_Log_logOnce(DTC_P002_ID);
    }
}

static void CONTROL_handleCommand(uint8 command)
{
    uint8 payload[FRAME_MAX_PAYLOAD] = {0U};
    uint8 count;

    switch (command)
    {
    case CMD_START_MONITORING:
        g_temperatureFaultSamples = 0U;
        g_distanceFaultSamples = 0U;
        PWM_Timer0_Start(CTRL_WINDOW_MOTOR_DUTY_CYCLE);
        CONTROL_readSensors();
        g_monitoring = 1U;
        CONTROL_sendFrame(RESP_ACK, payload, 0U);
        break;

    case CMD_STOP_MONITORING:
        g_monitoring = 0U;
        CONTROL_stopWindows();
        PWM_Timer0_Stop();
        CONTROL_sendFrame(RESP_ACK, payload, 0U);
        break;

    case CMD_SEND_LIVE_VALUES:
        if (g_monitoring != 0U)
        {
            payload[LIVE_IDX_TEMPERATURE] = g_temperature;
            payload[LIVE_IDX_DISTANCE_HIGH] = (uint8)(g_distance >> 8);
            payload[LIVE_IDX_DISTANCE_LOW] = (uint8)g_distance;
            payload[LIVE_IDX_WINDOW1] = g_windowState[0];
            payload[LIVE_IDX_WINDOW2] = g_windowState[1];
            CONTROL_sendFrame(RESP_LIVE_VALUES, payload, LIVE_VALUES_PAYLOAD_LEN);
        }
        else
        {
            CONTROL_sendFrame(RESP_NOT_ACTIVE, payload, 0U);
        }
        break;

    case CMD_SEND_LOGGED_FAULTS:
        count = DTC_Log_read(payload, FRAME_MAX_PAYLOAD);
        CONTROL_sendFrame(RESP_LOGGED_FAULTS, payload, count);
        break;

    default:
        break;
    }
}

static void CONTROL_pollUart(void)
{
    uint8 command = 0U;

    if (UART_receiveByteNonBlocking(&command) == UART_RX_OK)
    {
        CONTROL_handleCommand(command);
    }
}

void CONTROL_init(void)
{
    static const UART_ConfigType uart_config = {
        .bit_data = UART_8_BIT_DATA,
        .parity = UART_PARITY_DISABLED,
        .stop_bit = UART_1_STOP_BIT,
        .baud_rate = CTRL_UART_BAUD_RATE};

    static const ADC_ConfigType adc_config = {
        .ref_volt = CTRL_ADC_REF_VOLT,
        .prescaler = CTRL_ADC_PRESCALER};

    static const TWI_ConfigType twi_config = {
        .address = CTRL_TWI_OWN_ADDRESS,
        .bit_rate = CTRL_TWI_BIT_RATE};

    uint8 index;

    UART_init(&uart_config);
    ADC_init(&adc_config);
    TWI_init(&twi_config);
    DcMotor_Init();
    Ultrasonic_init();

    for (index = 0U; index < WINDOW_COUNT; index++)
    {
        GPIO_setupPinDirection(g_openPort[index], g_openPin[index], PIN_INPUT);
        GPIO_writePin(g_openPort[index], g_openPin[index], LOGIC_HIGH);
        GPIO_setupPinDirection(g_closePort[index], g_closePin[index], PIN_INPUT);
        GPIO_writePin(g_closePort[index], g_closePin[index], LOGIC_HIGH);
    }

    DTC_Log_init();
    sei();
}

void CONTROL_run(void)
{
    uint8 distanceValid;

    for (;;)
    {
        CONTROL_pollUart();

        if (g_monitoring != 0U)
        {
            distanceValid = CONTROL_readSensors();

            CONTROL_processWindows();

            if (distanceValid != 0U)
            {
                CONTROL_processFaults();
            }
        }
    }
}
