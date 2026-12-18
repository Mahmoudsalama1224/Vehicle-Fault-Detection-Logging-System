#ifndef TIMER_H_
#define TIMER_H_

#include "std_types.h"

typedef enum
{
    TIMER0_ID,
    TIMER1_ID,
    TIMER2_ID
} Timer_ID_Type;

typedef enum
{
    TIMER_NO_CLOCK,
    TIMER_F_CPU_CLOCK,
    TIMER_F_CPU_8,
    TIMER_F_CPU_64,
    TIMER_F_CPU_256,
    TIMER_F_CPU_1024
} Timer_ClockType;

typedef enum
{
    TIMER_NORMAL_MODE,
    TIMER_COMPARE_MODE
} Timer_ModeType;

typedef struct
{
    uint16 timer_InitialValue;
    uint16 timer_compare_MatchValue;
    Timer_ID_Type timer_ID;
    Timer_ClockType timer_clock;
    Timer_ModeType timer_mode;
} Timer_ConfigType;

void Timer_init(const Timer_ConfigType *Config_Ptr);
void Timer_deInit(Timer_ID_Type timer_type);
void Timer_setCallBack(void (*a_ptr)(void), Timer_ID_Type a_timer_ID);

#endif
