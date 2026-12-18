#include "system_config.h"
#include <avr/io.h>
#ifndef PE
#define PE UPE
#endif
#include "uart.h"
#include "common_macros.h"

void UART_init(const UART_ConfigType *Config_Ptr)
{
    uint16 ubrr_value;
    uint8 ucsrc_value;

    if ((Config_Ptr == NULL_PTR) || (Config_Ptr->baud_rate == 0UL))
    {
        return;
    }

    UCSRA = 0U;
    UCSRB = (1U << RXEN) | (1U << TXEN);

    ucsrc_value = (uint8)((1U << URSEL) | ((uint8)Config_Ptr->bit_data << UCSZ0));

    if (Config_Ptr->parity == UART_PARITY_EVEN)
    {
        ucsrc_value |= (1U << UPM1);
    }
    else if (Config_Ptr->parity == UART_PARITY_ODD)
    {
        ucsrc_value |= (uint8)((1U << UPM1) | (1U << UPM0));
    }
    else
    {
    }

    if (Config_Ptr->stop_bit == UART_2_STOP_BIT)
    {
        ucsrc_value |= (1U << USBS);
    }

    UCSRC = ucsrc_value;

    ubrr_value = (uint16)(((F_CPU + (8UL * Config_Ptr->baud_rate)) / (16UL * Config_Ptr->baud_rate)) - 1UL);
    UBRRH = (uint8)(ubrr_value >> 8);
    UBRRL = (uint8)ubrr_value;
}

void UART_sendByte(uint8 data)
{
    while (BIT_IS_CLEAR(UCSRA, UDRE))
    {
    }
    UDR = data;
}

uint8 UART_receiveByte(void)
{
    while (BIT_IS_CLEAR(UCSRA, RXC))
    {
    }
    return UDR;
}

uint8 UART_isDataAvailable(void)
{
    return BIT_IS_SET(UCSRA, RXC) ? 1U : 0U;
}

UART_RxStatusType UART_receiveByteNonBlocking(uint8 *data_Ptr)
{
    uint8 status;
    uint8 data;

    if (BIT_IS_CLEAR(UCSRA, RXC))
    {
        return UART_RX_NONE;
    }

    status = UCSRA;
    data = UDR;

    if ((status & ((1U << FE) | (1U << DOR) | (1U << PE))) != 0U)
    {
        return UART_RX_ERROR;
    }

    if (data_Ptr != NULL_PTR)
    {
        *data_Ptr = data;
    }
    return UART_RX_OK;
}

void UART_flushReceiver(void)
{
    volatile uint8 dummy;

    while (BIT_IS_SET(UCSRA, RXC))
    {
        dummy = UDR;
    }
    (void)dummy;
}
