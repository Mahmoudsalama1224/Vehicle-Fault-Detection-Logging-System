#include <avr/io.h>
#include <avr/interrupt.h>
#include "icu.h"
#include "gpio.h"
#include "common_macros.h"

#define ICU_PORT_ID PORTD_ID
#define ICU_PIN_ID PIN6_ID

static void (*volatile g_callBackPtr)(void) = 0;

ISR(TIMER1_CAPT_vect)
{
    if (g_callBackPtr != 0)
    {
        g_callBackPtr();
    }
}

void ICU_init(const ICU_ConfigType *Config_Ptr)
{
    if (Config_Ptr == NULL_PTR)
    {
        return;
    }

    GPIO_setupPinDirection(ICU_PORT_ID, ICU_PIN_ID, PIN_INPUT);

    TCCR1A = 0U;
    TCCR1B = (uint8)(((uint8)Config_Ptr->edge << ICES1) | (uint8)Config_Ptr->clock);
    TCNT1 = 0U;
    ICR1 = 0U;
    TIFR = (1U << ICF1);
    SET_BIT(TIMSK, TICIE1);
}

void ICU_setCallBack(void (*a_ptr)(void))
{
    g_callBackPtr = a_ptr;
}

void ICU_setEdgeDetectionType(ICU_EdgeType a_edgeType)
{
    if (a_edgeType == ICU_RISING)
    {
        SET_BIT(TCCR1B, ICES1);
    }
    else
    {
        CLEAR_BIT(TCCR1B, ICES1);
    }
    TIFR = (1U << ICF1);
}

uint16 ICU_getInputCaptureValue(void)
{
    return ICR1;
}

void ICU_clearTimerValue(void)
{
    TCNT1 = 0U;
}

void ICU_deInit(void)
{
    TCCR1A = 0U;
    TCCR1B = 0U;
    TCNT1 = 0U;
    ICR1 = 0U;
    CLEAR_BIT(TIMSK, TICIE1);
    g_callBackPtr = 0;
}
