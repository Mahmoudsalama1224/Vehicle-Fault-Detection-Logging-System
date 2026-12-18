#ifndef ADC_H_
#define ADC_H_

#include "std_types.h"

#define ADC_STEPS 1024UL

typedef enum
{
    ADC_REF_AREF = 0,
    ADC_REF_AVCC = 1,
    ADC_REF_INTERNAL_2_56V = 3
} ADC_ReferenceVolatge;

typedef enum
{
    ADC_PRESCALER_2 = 1,
    ADC_PRESCALER_4,
    ADC_PRESCALER_8,
    ADC_PRESCALER_16,
    ADC_PRESCALER_32,
    ADC_PRESCALER_64,
    ADC_PRESCALER_128
} ADC_Prescaler;

typedef struct
{
    ADC_ReferenceVolatge ref_volt;
    ADC_Prescaler prescaler;
} ADC_ConfigType;

void ADC_init(const ADC_ConfigType *Config_Ptr);
uint16 ADC_readChannel(uint8 channel_num);

#endif
