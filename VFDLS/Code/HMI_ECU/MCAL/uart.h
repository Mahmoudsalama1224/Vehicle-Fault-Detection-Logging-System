#ifndef UART_H_
#define UART_H_

#include "std_types.h"

typedef enum
{
    UART_5_BIT_DATA,
    UART_6_BIT_DATA,
    UART_7_BIT_DATA,
    UART_8_BIT_DATA
} UART_BitDataType;

typedef enum
{
    UART_PARITY_DISABLED,
    UART_PARITY_EVEN,
    UART_PARITY_ODD
} UART_ParityType;

typedef enum
{
    UART_1_STOP_BIT,
    UART_2_STOP_BIT
} UART_StopBitType;

typedef uint32 UART_BaudRateType;

typedef struct
{
    UART_BitDataType bit_data;
    UART_ParityType parity;
    UART_StopBitType stop_bit;
    UART_BaudRateType baud_rate;
} UART_ConfigType;

typedef enum
{
    UART_RX_OK,
    UART_RX_NONE,
    UART_RX_ERROR
} UART_RxStatusType;

void UART_init(const UART_ConfigType *Config_Ptr);
void UART_sendByte(uint8 data);
uint8 UART_receiveByte(void);
uint8 UART_isDataAvailable(void);
UART_RxStatusType UART_receiveByteNonBlocking(uint8 *data_Ptr);
void UART_flushReceiver(void);


#endif


