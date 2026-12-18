#ifndef GPIO_H_
#define GPIO_H_

#include "std_types.h"

#define NUM_OF_PORTS 4U
#define NUM_OF_PINS_PER_PORT 8U

#define PORTA_ID 0U
#define PORTB_ID 1U
#define PORTC_ID 2U
#define PORTD_ID 3U

#define PIN0_ID 0U
#define PIN1_ID 1U
#define PIN2_ID 2U
#define PIN3_ID 3U

#define PIN4_ID 4U
#define PIN5_ID 5U
#define PIN6_ID 6U
#define PIN7_ID 7U

typedef enum
{
    PIN_INPUT,
    PIN_OUTPUT
} GPIO_PinDirectionType;

typedef enum
{
    PORT_INPUT = 0x00,
    PORT_OUTPUT = 0xFF
} GPIO_PortDirectionType;

void GPIO_setupPinDirection(uint8 port_num, uint8 pin_num, GPIO_PinDirectionType direction);
void GPIO_writePin(uint8 port_num, uint8 pin_num, uint8 value);
uint8 GPIO_readPin(uint8 port_num, uint8 pin_num);
void GPIO_setupPortDirection(uint8 port_num, uint8 direction);
void GPIO_writePort(uint8 port_num, uint8 value);
uint8 GPIO_readPort(uint8 port_num);

#endif
