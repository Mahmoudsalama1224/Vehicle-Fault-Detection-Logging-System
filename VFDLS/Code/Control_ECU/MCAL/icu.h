#ifndef ICU_H_
#define ICU_H_

#include "std_types.h"

typedef enum
{
    ICU_NO_CLOCK,
    ICU_F_CPU_CLOCK,
    ICU_F_CPU_8,
    ICU_F_CPU_64,
    ICU_F_CPU_256,
    ICU_F_CPU_1024
} ICU_Clock;

typedef enum
{
    ICU_FALLING,
    ICU_RISING
} ICU_EdgeType;

typedef struct
{
    ICU_Clock clock;
    ICU_EdgeType edge;
} ICU_ConfigType;

void ICU_init(const ICU_ConfigType *Config_Ptr);
void ICU_setCallBack(void (*a_ptr)(void));
void ICU_setEdgeDetectionType(ICU_EdgeType a_edgeType);
uint16 ICU_getInputCaptureValue(void);
void ICU_clearTimerValue(void);
void ICU_deInit(void);

#endif
