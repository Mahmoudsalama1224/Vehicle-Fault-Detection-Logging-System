#ifndef KEYPAD_H_
#define KEYPAD_H_

#include "std_types.h"

#define KEYPAD_NO_KEY 0U

void KEYPAD_init(void);
uint8 KEYPAD_getKey(void);

#endif
