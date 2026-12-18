#ifndef DTC_LOG_H_
#define DTC_LOG_H_

#include "std_types.h"

void DTC_Log_init(void);
uint8 DTC_Log_logOnce(uint8 dtc_id);
uint8 DTC_Log_read(uint8 *buffer, uint8 max_length);

#endif
