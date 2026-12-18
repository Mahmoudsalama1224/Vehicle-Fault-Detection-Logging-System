#include <avr/io.h>
#include "adc.h"
#include "common_macros.h"

void ADC_init(const ADC_ConfigType *Config_Ptr)
{
    if (Config_Ptr == NULL_PTR)
    {
        return;
    }

    ADMUX = (uint8)((uint8)Config_Ptr->ref_volt << REFS0);
    ADCSRA = (uint8)((1U << ADEN) | (uint8)Config_Ptr->prescaler);
}

uint16 ADC_readChannel(uint8 channel_num)
{
    ADMUX = (uint8)((ADMUX & 0xE0U) | (channel_num & 0x07U));
    SET_BIT(ADCSRA, ADSC);

    while (BIT_IS_CLEAR(ADCSRA, ADIF))
    {
    }

    SET_BIT(ADCSRA, ADIF);
    return ADC;
}
