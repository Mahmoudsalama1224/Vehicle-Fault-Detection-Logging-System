#include "system_config.h"
#include <util/delay.h>
#include "external_eeprom.h"
#include "twi.h"

#define EEPROM_CONTROL_BASE 0xA0U

static uint8 EEPROM_controlByte(uint16 address, uint8 read_flag)
{
    return (uint8)(EEPROM_CONTROL_BASE | (uint8)((address & 0x0700U) >> 7) | read_flag);
}

static uint8 EEPROM_waitWriteComplete(uint16 address)
{
    uint8 attempts = EEPROM_ACK_POLL_ATTEMPTS;
    uint8 status;

    while (attempts > 0U)
    {
        status = TWI_start();
        if ((status == TWI_START) || (status == TWI_REP_START))
        {
            if (TWI_writeByte(EEPROM_controlByte(address, 0U)) == TWI_MT_SLA_W_ACK)
            {
                TWI_stop();
                return EEPROM_SUCCESS;
            }
        }
        TWI_stop();
        _delay_us(200);
        attempts--;
    }

    return EEPROM_ERROR;
}

uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data)
{
    if (u16addr >= EEPROM_SIZE_BYTES)
    {
        return EEPROM_ERROR;
    }

    if (TWI_start() != TWI_START)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_writeByte(EEPROM_controlByte(u16addr, 0U)) != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_writeByte((uint8)u16addr) != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_writeByte(u8data) != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    TWI_stop();
    return EEPROM_waitWriteComplete(u16addr);
}

uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data)
{
    if ((u16addr >= EEPROM_SIZE_BYTES) || (u8data == NULL_PTR))
    {
        return EEPROM_ERROR;
    }

    if (TWI_start() != TWI_START)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_writeByte(EEPROM_controlByte(u16addr, 0U)) != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_writeByte((uint8)u16addr) != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_start() != TWI_REP_START)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_writeByte(EEPROM_controlByte(u16addr, 1U)) != TWI_MR_SLA_R_ACK)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    if (TWI_readByteWithNACK(u8data) != TWI_MR_DATA_NACK)
    {
        TWI_stop();
        return EEPROM_ERROR;
    }

    TWI_stop();
    return EEPROM_SUCCESS;
}
