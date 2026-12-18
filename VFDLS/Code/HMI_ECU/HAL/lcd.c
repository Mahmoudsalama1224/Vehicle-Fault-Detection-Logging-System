#include "system_config.h"
#include <util/delay.h>
#include "lcd.h"
#include "gpio.h"
#include "hmi_config.h"

static const uint8 g_rowBase[4] = {0x00U, 0x40U, (uint8)LCD_COLUMNS, (uint8)(0x40U + LCD_COLUMNS)};

static void LCD_write(uint8 value, uint8 register_select)
{
    GPIO_writePin(LCD_RS_PORT_ID, LCD_RS_PIN_ID, register_select);
    GPIO_writePort(LCD_DATA_PORT_ID, value);
    _delay_us(2);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_HIGH);
    _delay_us(2);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);
    _delay_us(100);
}

void LCD_init(void)
{
    GPIO_setupPinDirection(LCD_RS_PORT_ID, LCD_RS_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(LCD_E_PORT_ID, LCD_E_PIN_ID, PIN_OUTPUT);
    GPIO_setupPortDirection(LCD_DATA_PORT_ID, PORT_OUTPUT);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);

    _delay_ms(50);
    LCD_write(0x38U, LOGIC_LOW);
    _delay_ms(5);
    LCD_write(0x38U, LOGIC_LOW);
    _delay_ms(1);
    LCD_write(0x38U, LOGIC_LOW);
    _delay_ms(1);
    LCD_write(0x38U, LOGIC_LOW);
    LCD_write(0x0CU, LOGIC_LOW);
    LCD_write(0x06U, LOGIC_LOW);
    LCD_sendCommand(LCD_CLEAR_COMMAND);
}

void LCD_sendCommand(uint8 command)
{
    LCD_write(command, LOGIC_LOW);
    if ((command == LCD_CLEAR_COMMAND) || (command == 0x02U))
    {
        _delay_ms(3);
    }
}

void LCD_displayCharacter(uint8 data)
{
    LCD_write(data, LOGIC_HIGH);
}

void LCD_displayString(const char *Str)
{
    while (*Str != '\0')
    {
        LCD_displayCharacter((uint8)*Str);
        Str++;
    }
}

void LCD_moveCursor(uint8 row, uint8 col)
{
    if (row > 3U)
    {
        row = 3U;
    }
    LCD_sendCommand((uint8)(0x80U | (uint8)(g_rowBase[row] + col)));
}

void LCD_displayStringRowColumn(uint8 row, uint8 col, const char *Str)
{
    LCD_moveCursor(row, col);
    LCD_displayString(Str);
}

void LCD_displayLine(uint8 row, const char *Str)
{
    uint8 index = 0U;

    LCD_moveCursor(row, 0U);
    while ((index < LCD_COLUMNS) && (Str[index] != '\0'))
    {
        LCD_displayCharacter((uint8)Str[index]);
        index++;
    }
    while (index < LCD_COLUMNS)
    {
        LCD_displayCharacter((uint8)' ');
        index++;
    }
}

void LCD_clearScreen(void)
{
    LCD_sendCommand(LCD_CLEAR_COMMAND);
}
