#ifndef TWI_H_
#define TWI_H_

#include "std_types.h"

#define TWI_START 0x08U
#define TWI_REP_START 0x10U
#define TWI_MT_SLA_W_ACK 0x18U
#define TWI_MT_DATA_ACK 0x28U
#define TWI_MR_SLA_R_ACK 0x40U
#define TWI_MR_DATA_ACK 0x50U
#define TWI_MR_DATA_NACK 0x58U
#define TWI_STATUS_TIMEOUT 0xFFU

#define TWI_TIMEOUT_LOOPS 60000U

typedef uint8 TWI_AddressType;
typedef uint32 TWI_BaudRateType;

typedef struct
{
    TWI_AddressType address;
    TWI_BaudRateType bit_rate;
} TWI_ConfigType;

void TWI_init(const TWI_ConfigType *Config_Ptr);
uint8 TWI_start(void);
void TWI_stop(void);
uint8 TWI_writeByte(uint8 data);
uint8 TWI_readByteWithACK(uint8 *data_Ptr);
uint8 TWI_readByteWithNACK(uint8 *data_Ptr);
uint8 TWI_getStatus(void);

#endif
