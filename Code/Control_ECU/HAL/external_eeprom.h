#ifndef EXTERNAL_EEPROM_H_
#define EXTERNAL_EEPROM_H_

#include "std_types.h"

#define EEPROM_SUCCESS 1U
#define EEPROM_ERROR 0U

#define EEPROM_SIZE_BYTES 2048U
#define EEPROM_ACK_POLL_ATTEMPTS 100U

uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data);
uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data);

#endif
