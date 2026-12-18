#include <avr/io.h>
#include "pwm.h"
#include "gpio.h"

void PWM_Timer0_Start(uint8 duty_cycle)
{
    if (duty_cycle == 0U)
    {
        PWM_Timer0_Stop();
        return;
    }

    if (duty_cycle > 100U)
    {
        duty_cycle = 100U;
    }

    GPIO_setupPinDirection(PWM_OC0_PORT_ID, PWM_OC0_PIN_ID, PIN_OUTPUT);
    TCNT0 = 0U;
    OCR0 = (uint8)(((uint16)duty_cycle * 255U) / 100U);
    TCCR0 = (uint8)((1U << WGM00) | (1U << WGM01) | (1U << COM01) | (1U << CS01) | (1U << CS00));
}

void PWM_Timer0_Stop(void)
{
    TCCR0 = 0U;
    GPIO_setupPinDirection(PWM_OC0_PORT_ID, PWM_OC0_PIN_ID, PIN_OUTPUT);
    GPIO_writePin(PWM_OC0_PORT_ID, PWM_OC0_PIN_ID, LOGIC_LOW);
}
