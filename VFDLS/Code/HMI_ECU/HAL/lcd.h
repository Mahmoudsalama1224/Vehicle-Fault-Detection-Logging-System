#ifndef LCD_H_
#define LCD_H_

#include "std_types.h"

#define LCD_CLEAR_COMMAND 0x01U

void LCD_init(void);
void LCD_sendCommand(uint8 command);
void LCD_displayCharacter(uint8 data);
void LCD_displayString(const char *Str);
void LCD_moveCursor(uint8 row, uint8 col);
void LCD_displayStringRowColumn(uint8 row, uint8 col, const char *Str);
void LCD_displayLine(uint8 row, const char *Str);
void LCD_clearScreen(void);

#endif
