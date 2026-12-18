#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"

#define TIMER_COUNT 3U

static void (*volatile g_callBack[TIMER_COUNT])(void) = {0, 0, 0};

static const uint8 g_timer2ClockSelect[6] = {0U, 1U, 2U, 4U, 6U, 7U};

void Timer_init(const Timer_ConfigType *Config_Ptr)
{
    uint8 clock_bits;

    if (Config_Ptr == NULL_PTR)
    {
        return;
    }

    if (Config_Ptr->timer_clock > TIMER_F_CPU_1024)
    {
        return;
    }

    switch (Config_Ptr->timer_ID)
    {
    case TIMER0_ID:
        TIMSK &= (uint8)(~((1U << OCIE0) | (1U << TOIE0)));
        TIFR = (uint8)((1U << OCF0) | (1U << TOV0));
        TCNT0 = (uint8)Config_Ptr->timer_InitialValue;
        if (Config_Ptr->timer_mode == TIMER_COMPARE_MODE)
        {
            OCR0 = (uint8)Config_Ptr->timer_compare_MatchValue;
            TIMSK |= (1U << OCIE0);
            TCCR0 = (uint8)((1U << WGM01) | (uint8)Config_Ptr->timer_clock);
        }
        else
        {
            TIMSK |= (1U << TOIE0);
            TCCR0 = (uint8)Config_Ptr->timer_clock;
        }
        break;

    case TIMER1_ID:
        TIMSK &= (uint8)(~((1U << OCIE1A) | (1U << TOIE1)));
        TIFR = (uint8)((1U << OCF1A) | (1U << TOV1));
        TCCR1A = 0U;
        TCNT1 = Config_Ptr->timer_InitialValue;
        if (Config_Ptr->timer_mode == TIMER_COMPARE_MODE)
        {
            OCR1A = Config_Ptr->timer_compare_MatchValue;
            TIMSK |= (1U << OCIE1A);
            TCCR1B = (uint8)((1U << WGM12) | (uint8)Config_Ptr->timer_clock);
        }
        else
        {
            TIMSK |= (1U << TOIE1);
            TCCR1B = (uint8)Config_Ptr->timer_clock;
        }
        break;

    case TIMER2_ID:
        clock_bits = g_timer2ClockSelect[Config_Ptr->timer_clock];
        TIMSK &= (uint8)(~((1U << OCIE2) | (1U << TOIE2)));
        TIFR = (uint8)((1U << OCF2) | (1U << TOV2));
        TCNT2 = (uint8)Config_Ptr->timer_InitialValue;
        if (Config_Ptr->timer_mode == TIMER_COMPARE_MODE)
        {
            OCR2 = (uint8)Config_Ptr->timer_compare_MatchValue;
            TIMSK |= (1U << OCIE2);
            TCCR2 = (uint8)((1U << WGM21) | clock_bits);
        }
        else
        {
            TIMSK |= (1U << TOIE2);
            TCCR2 = clock_bits;
        }
        break;

    default:
        break;
    }
}

void Timer_deInit(Timer_ID_Type timer_type)
{
    switch (timer_type)
    {
    case TIMER0_ID:
        TCCR0 = 0U;
        TIMSK &= (uint8)(~((1U << OCIE0) | (1U << TOIE0)));
        break;
    case TIMER1_ID:
        TCCR1A = 0U;
        TCCR1B = 0U;
        TIMSK &= (uint8)(~((1U << OCIE1A) | (1U << TOIE1)));
        break;
    case TIMER2_ID:
        TCCR2 = 0U;
        TIMSK &= (uint8)(~((1U << OCIE2) | (1U << TOIE2)));
        break;
    default:
        break;
    }
}

void Timer_setCallBack(void (*a_ptr)(void), Timer_ID_Type a_timer_ID)
{
    if ((uint8)a_timer_ID < TIMER_COUNT)
    {
        g_callBack[a_timer_ID] = a_ptr;
    }
}

ISR(TIMER0_OVF_vect)
{
    if (g_callBack[TIMER0_ID] != 0)
    {
        g_callBack[TIMER0_ID]();
    }
}

ISR(TIMER0_COMP_vect)
{
    if (g_callBack[TIMER0_ID] != 0)
    {
        g_callBack[TIMER0_ID]();
    }
}

ISR(TIMER1_OVF_vect)
{
    if (g_callBack[TIMER1_ID] != 0)
    {
        g_callBack[TIMER1_ID]();
    }
}

ISR(TIMER1_COMPA_vect)
{
    if (g_callBack[TIMER1_ID] != 0)
    {
        g_callBack[TIMER1_ID]();
    }
}

ISR(TIMER2_OVF_vect)
{
    if (g_callBack[TIMER2_ID] != 0)
    {
        g_callBack[TIMER2_ID]();
    }
}

ISR(TIMER2_COMP_vect)
{
    if (g_callBack[TIMER2_ID] != 0)
    {
        g_callBack[TIMER2_ID]();
    }
}
