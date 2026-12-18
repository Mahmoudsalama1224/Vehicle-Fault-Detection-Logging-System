#include "system_config.h"
#include <avr/io.h>
#include "twi.h"
#include "common_macros.h"

static uint8 TWI_waitForFlag(void)
{
    uint16 timeout = TWI_TIMEOUT_LOOPS;

    while (BIT_IS_CLEAR(TWCR, TWINT))
    {
        if (timeout == 0U)
        {
            return 0U;
        }
        timeout--;
    }
    return 1U;
}

void TWI_init(const TWI_ConfigType *Config_Ptr)
{
    if ((Config_Ptr == NULL_PTR) || (Config_Ptr->bit_rate == 0UL))
    {
        return;
    }

    TWBR = (uint8)(((F_CPU / Config_Ptr->bit_rate) - 16UL) / 2UL);
    TWSR = 0U;
    TWAR = (uint8)(Config_Ptr->address << 1);
    TWCR = (1U << TWEN);
}

uint8 TWI_start(void)
{
    TWCR = (uint8)((1U << TWINT) | (1U << TWSTA) | (1U << TWEN));

    if (TWI_waitForFlag() == 0U)
    {
        return TWI_STATUS_TIMEOUT;
    }
    return TWI_getStatus();
}

void TWI_stop(void)
{
    uint16 timeout = TWI_TIMEOUT_LOOPS;

    TWCR = (uint8)((1U << TWINT) | (1U << TWSTO) | (1U << TWEN));

    while (BIT_IS_SET(TWCR, TWSTO) && (timeout > 0U))
    {
        timeout--;
    }
}

uint8 TWI_writeByte(uint8 data)
{
    TWDR = data;
    TWCR = (uint8)((1U << TWINT) | (1U << TWEN));

    if (TWI_waitForFlag() == 0U)
    {
        return TWI_STATUS_TIMEOUT;
    }
    return TWI_getStatus();
}

uint8 TWI_readByteWithACK(uint8 *data_Ptr)
{
    TWCR = (uint8)((1U << TWINT) | (1U << TWEN) | (1U << TWEA));

    if (TWI_waitForFlag() == 0U)
    {
        return TWI_STATUS_TIMEOUT;
    }
    if (data_Ptr != NULL_PTR)
    {
        *data_Ptr = TWDR;
    }
    return TWI_getStatus();
}

uint8 TWI_readByteWithNACK(uint8 *data_Ptr)
{
    TWCR = (uint8)((1U << TWINT) | (1U << TWEN));

    if (TWI_waitForFlag() == 0U)
    {
        return TWI_STATUS_TIMEOUT;
    }
    if (data_Ptr != NULL_PTR)
    {
        *data_Ptr = TWDR;
    }
    return TWI_getStatus();
}

uint8 TWI_getStatus(void)
{
    return (uint8)(TWSR & 0xF8U);
}
