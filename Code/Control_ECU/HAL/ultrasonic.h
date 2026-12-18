#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "std_types.h"

#define ULTRASONIC_INVALID_DISTANCE 0xFFFFU

void Ultrasonic_init(void);
uint16 Ultrasonic_readDistance(void);

#endif
