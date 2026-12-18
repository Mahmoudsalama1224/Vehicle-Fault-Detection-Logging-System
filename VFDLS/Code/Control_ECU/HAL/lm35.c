#include "lm35.h"
#include "adc.h"
#include "control_config.h"

uint8 LM35_getTemperature(void)
{
    uint32 adc_value = ADC_readChannel(CTRL_ADC_CHANNEL_LM35);
    uint32 divisor = ADC_STEPS * LM35_MV_PER_DEGREE;
    uint32 temperature = ((adc_value * CTRL_ADC_REF_MV) + (divisor / 2UL)) / divisor;

    if (temperature > LM35_MAX_TEMPERATURE_C)
    {
        temperature = LM35_MAX_TEMPERATURE_C;
    }

    return (uint8)temperature;
}
