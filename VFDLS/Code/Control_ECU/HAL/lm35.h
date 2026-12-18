#ifndef LM35_H_
#define LM35_H_

#include "std_types.h"

#define LM35_MV_PER_DEGREE 10UL
#define LM35_MAX_TEMPERATURE_C 150U

uint8 LM35_getTemperature(void);

#endif
