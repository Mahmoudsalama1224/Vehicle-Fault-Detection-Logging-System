MCU = atmega32
F_CPU = 8000000UL
TARGET = VFDLS_HMI
SRCS = APP/main.c APP/hmi_app.c HAL/lcd.c HAL/keypad.c MCAL/gpio.c MCAL/uart.c MCAL/timer.c
INCS = -ICommon -IConfig -IMCAL -IHAL -IAPP
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu99 -Wall -Wextra $(INCS)

REQUIRED = Common/std_types.h Common/common_macros.h Config/system_config.h Config/hmi_config.h $(SRCS)
$(foreach f,$(REQUIRED),$(if $(wildcard $(f)),,$(error Missing file: $(f). Copy the COMPLETE project folder (Common, Config, MCAL, HAL, APP), not only some folders)))

all: $(TARGET).hex

$(TARGET).elf: $(SRCS) $(wildcard */*.h)
	avr-gcc $(CFLAGS) $(SRCS) -o $@

$(TARGET).hex: $(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@
	avr-size $<

clean:
	-rm -f $(TARGET).elf $(TARGET).hex

.PHONY: all clean
