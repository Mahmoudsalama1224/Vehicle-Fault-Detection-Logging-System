#include "system_config.h"
#include <util/delay.h>
#include "keypad.h"
#include "gpio.h"
#include "hmi_config.h"

#define KEYPAD_ROWS 4U
#define KEYPAD_COLS 4U

#if (KEYPAD_LAYOUT == KEYPAD_LAYOUT_STANDARD)
static const uint8 g_keyMap[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};
#else
static const uint8 g_keyMap[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'7', '8', '9', '/'},
    {'4', '5', '6', '*'},
    {'1', '2', '3', '-'},
    {'C', '0', '=', '+'}};
#endif

static uint8 KEYPAD_scan(void)
{
    uint8 row;
    uint8 col;
    uint8 other;

    for (col = 0U; col < KEYPAD_COLS; col++)
    {
        for (other = 0U; other < KEYPAD_COLS; other++)
        {
            if (other == col)
            {
                GPIO_writePin(KEYPAD_COL_PORT_ID, (uint8)(KEYPAD_FIRST_COL_PIN_ID + other), LOGIC_LOW);
                GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, (uint8)(KEYPAD_FIRST_COL_PIN_ID + other), PIN_OUTPUT);
            }
            else
            {
                GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, (uint8)(KEYPAD_FIRST_COL_PIN_ID + other), PIN_INPUT);
                GPIO_writePin(KEYPAD_COL_PORT_ID, (uint8)(KEYPAD_FIRST_COL_PIN_ID + other), LOGIC_HIGH);
            }
        }

        _delay_us(10);

        for (row = 0U; row < KEYPAD_ROWS; row++)
        {
            if (GPIO_readPin(KEYPAD_ROW_PORT_ID, (uint8)(KEYPAD_FIRST_ROW_PIN_ID + row)) == LOGIC_LOW)
            {
                return g_keyMap[row][col];
            }
        }
    }

    return KEYPAD_NO_KEY;
}

void KEYPAD_init(void)
{
    uint8 index;

    for (index = 0U; index < KEYPAD_ROWS; index++)
    {
        GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, (uint8)(KEYPAD_FIRST_ROW_PIN_ID + index), PIN_INPUT);
        GPIO_writePin(KEYPAD_ROW_PORT_ID, (uint8)(KEYPAD_FIRST_ROW_PIN_ID + index), LOGIC_HIGH);
    }
    for (index = 0U; index < KEYPAD_COLS; index++)
    {
        GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, (uint8)(KEYPAD_FIRST_COL_PIN_ID + index), PIN_INPUT);
        GPIO_writePin(KEYPAD_COL_PORT_ID, (uint8)(KEYPAD_FIRST_COL_PIN_ID + index), LOGIC_HIGH);
    }
}

uint8 KEYPAD_getKey(void)
{
    static uint8 s_lastKey = KEYPAD_NO_KEY;
    uint8 key = KEYPAD_scan();

    if (key == KEYPAD_NO_KEY)
    {
        s_lastKey = KEYPAD_NO_KEY;
        return KEYPAD_NO_KEY;
    }

    if (s_lastKey != KEYPAD_NO_KEY)
    {
        return KEYPAD_NO_KEY;
    }

    _delay_ms(KEYPAD_DEBOUNCE_MS);
    if (KEYPAD_scan() != key)
    {
        return KEYPAD_NO_KEY;
    }

    s_lastKey = key;
    return key;
}
