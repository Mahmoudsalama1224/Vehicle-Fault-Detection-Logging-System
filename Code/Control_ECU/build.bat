@echo off
set MCU=atmega32
set F_CPU=8000000UL
set TARGET=VFDLS_Control
set SRCS=APP\main.c APP\control_app.c APP\dtc_log.c HAL\lm35.c HAL\ultrasonic.c HAL\dc_motor.c HAL\external_eeprom.c MCAL\gpio.c MCAL\uart.c MCAL\adc.c MCAL\pwm.c MCAL\twi.c MCAL\icu.c
set INCS=-ICommon -IConfig -IMCAL -IHAL -IAPP
if not exist Config\system_config.h goto missing
if not exist Config\control_config.h goto missing
if not exist Common\std_types.h goto missing
avr-gcc -mmcu=%MCU% -DF_CPU=%F_CPU% -Os -std=gnu99 -Wall -Wextra %INCS% %SRCS% -o %TARGET%.elf
if errorlevel 1 goto fail
avr-objcopy -O ihex -R .eeprom %TARGET%.elf %TARGET%.hex
if errorlevel 1 goto fail
avr-size %TARGET%.elf
echo Build OK: %TARGET%.hex
exit /b 0
:missing
echo ERROR: Config or Common files are missing. Copy the COMPLETE project folder (Common, Config, MCAL, HAL, APP).
exit /b 1
:fail
echo Build FAILED
exit /b 1
