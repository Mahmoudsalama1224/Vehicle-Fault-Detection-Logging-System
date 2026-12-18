#include <avr/io.h>
#include "gpio.h"
#include "common_macros.h"

static volatile uint8 *const g_ddrReg[NUM_OF_PORTS] = {&DDRA, &DDRB, &DDRC, &DDRD};
static volatile uint8 *const g_portReg[NUM_OF_PORTS] = {&PORTA, &PORTB, &PORTC, &PORTD};
static volatile uint8 *const g_pinReg[NUM_OF_PORTS] = {&PINA, &PINB, &PINC, &PIND};

void GPIO_setupPinDirection(uint8 port_num, uint8 pin_num, GPIO_PinDirectionType direction)
{
    if ((port_num >= NUM_OF_PORTS) || (pin_num >= NUM_OF_PINS_PER_PORT))
    {
        return;
    }

    if (direction == PIN_OUTPUT)
    {
        SET_BIT(*g_ddrReg[port_num], pin_num);
    }
    else
    {
        CLEAR_BIT(*g_ddrReg[port_num], pin_num);
    }
}

void GPIO_writePin(uint8 port_num, uint8 pin_num, uint8 value)
{
    if ((port_num >= NUM_OF_PORTS) || (pin_num >= NUM_OF_PINS_PER_PORT))
    {
        return;
    }

    if (value == LOGIC_HIGH)
    {
        SET_BIT(*g_portReg[port_num], pin_num);
    }
    else
    {
        CLEAR_BIT(*g_portReg[port_num], pin_num);
    }
}

uint8 GPIO_readPin(uint8 port_num, uint8 pin_num)
{
    if ((port_num >= NUM_OF_PORTS) || (pin_num >= NUM_OF_PINS_PER_PORT))
    {
        return LOGIC_LOW;
    }

    return BIT_IS_SET(*g_pinReg[port_num], pin_num) ? LOGIC_HIGH : LOGIC_LOW;
}

void GPIO_setupPortDirection(uint8 port_num, uint8 direction)
{
    if (port_num >= NUM_OF_PORTS)
    {
        return;
    }

    *g_ddrReg[port_num] = direction;
}

void GPIO_writePort(uint8 port_num, uint8 value)
{
    if (port_num >= NUM_OF_PORTS)
    {
        return;
    }

    *g_portReg[port_num] = value;
}

uint8 GPIO_readPort(uint8 port_num)
{
    if (port_num >= NUM_OF_PORTS)
    {
        return 0U;
    }

    return *g_pinReg[port_num];
}
