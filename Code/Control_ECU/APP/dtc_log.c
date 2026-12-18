#include "std_types.h"
#include "control_config.h"
#include "external_eeprom.h"
#include "dtc_log.h"

#define DTC_MAX_ID 8U

static uint8 g_loggedMask = 0U;

static uint8 DTC_Log_readCount(uint8 *count_Ptr)
{
    uint8 count = 0U;

    if (EEPROM_readByte(DTC_LOG_BASE_ADDRESS, &count) != EEPROM_SUCCESS)
    {
        return EEPROM_ERROR;
    }

    if (count > DTC_LOG_MAX_ENTRIES)
    {
        count = 0U;
    }

    *count_Ptr = count;
    return EEPROM_SUCCESS;
}

void DTC_Log_init(void)
{
    uint8 count = 0U;
    uint8 index;
    uint8 dtc_id = 0U;

    g_loggedMask = 0U;

    if (DTC_Log_readCount(&count) != EEPROM_SUCCESS)
    {
        return;
    }

    for (index = 0U; index < count; index++)
    {
        if ((EEPROM_readByte((uint16)(DTC_LOG_BASE_ADDRESS + 1U + index), &dtc_id) == EEPROM_SUCCESS) && (dtc_id < DTC_MAX_ID))
        {
            g_loggedMask |= (uint8)(1U << dtc_id);
        }
    }
}

uint8 DTC_Log_logOnce(uint8 dtc_id)
{
    uint8 count = 0U;

    if (dtc_id >= DTC_MAX_ID)
    {
        return 0U;
    }

    if ((g_loggedMask & (1U << dtc_id)) != 0U)
    {
        return 0U;
    }

    if (DTC_Log_readCount(&count) != EEPROM_SUCCESS)
    {
        return 0U;
    }

    if (count >= DTC_LOG_MAX_ENTRIES)
    {
        g_loggedMask |= (uint8)(1U << dtc_id);
        return 0U;
    }

    if (EEPROM_writeByte((uint16)(DTC_LOG_BASE_ADDRESS + 1U + count), dtc_id) != EEPROM_SUCCESS)
    {
        return 0U;
    }

    if (EEPROM_writeByte(DTC_LOG_BASE_ADDRESS, (uint8)(count + 1U)) != EEPROM_SUCCESS)
    {
        return 0U;
    }

    g_loggedMask |= (uint8)(1U << dtc_id);
    return 1U;
}

uint8 DTC_Log_read(uint8 *buffer, uint8 max_length)
{
    uint8 count = 0U;
    uint8 index;

    if ((buffer == NULL_PTR) || (DTC_Log_readCount(&count) != EEPROM_SUCCESS))
    {
        return 0U;
    }

    if (count > max_length)
    {
        count = max_length;
    }

    for (index = 0U; index < count; index++)
    {
        if (EEPROM_readByte((uint16)(DTC_LOG_BASE_ADDRESS + 1U + index), &buffer[index]) != EEPROM_SUCCESS)
        {
            return index;
        }
    }

    return count;
}
