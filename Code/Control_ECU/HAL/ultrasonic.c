#include "system_config.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "ultrasonic.h"
#include "control_config.h"
#include "gpio.h"
#include "icu.h"

static volatile uint8 g_edgeCount = 0U;
static volatile uint16 g_pulseTicks = 0U;

static void Ultrasonic_edgeProcessing(void)
{
    if (g_edgeCount < 3U)
    {
        g_edgeCount++;
    }

    if (g_edgeCount == 1U)
    {
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(ICU_FALLING);
    }
    else if (g_edgeCount == 2U)
    {
        g_pulseTicks = ICU_getInputCaptureValue();
        ICU_setEdgeDetectionType(ICU_RISING);
    }
    else
    {
    }
}

static void Ultrasonic_trigger(void)
{
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_HIGH);
    _delay_us(15);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_LOW);
}

void Ultrasonic_init(void)
{
    static const ICU_ConfigType icu_config = {
        .clock = ULTRASONIC_ICU_CLOCK,
        .edge = ICU_RISING};

    GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, PIN_OUTPUT);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_LOW);

    ICU_setCallBack(Ultrasonic_edgeProcessing);
    ICU_init(&icu_config);
}

uint16 Ultrasonic_readDistance(void)
{
    uint32 polls = 0UL;
    uint32 pulse_us;
    uint32 distance;
    uint16 ticks;
    uint8 sreg;

    ICU_setEdgeDetectionType(ICU_RISING);
    g_edgeCount = 0U;
    g_pulseTicks = 0U;

    Ultrasonic_trigger();

    while ((g_edgeCount < 2U) && (polls < ULTRASONIC_TIMEOUT_POLLS))
    {
        _delay_us(ULTRASONIC_POLL_US);
        polls++;
    }

    if (g_edgeCount < 2U)
    {
    	return ULTRASONIC_INVALID_DISTANCE;
    }

    sreg = SREG;
    cli();
    ticks = g_pulseTicks;
    SREG = sreg;

    pulse_us = ((uint32)ticks * ULTRASONIC_ICU_PRESCALER) / (F_CPU / 1000000UL);
    distance = (pulse_us + (ULTRASONIC_US_PER_CM / 2UL)) / ULTRASONIC_US_PER_CM;

    if (distance > ULTRASONIC_MAX_DISTANCE_CM)
    {
        distance = ULTRASONIC_MAX_DISTANCE_CM;
    }

    return (uint16)distance;
}
