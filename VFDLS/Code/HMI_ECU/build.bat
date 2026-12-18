@echo off
set MCU=atmega32
set F_CPU=8000000UL
set TARGET=VFDLS_HMI
set SRCS=APP\main.c APP\hmi_app.c HAL\lcd.c HAL\keypad.c MCAL\gpio.c MCAL\uart.c MCAL\timer.c
set INCS=-ICommon -IConfig -IMCAL -IHAL -IAPP
if not exist Config\system_config.h goto missing
if not exist Config\hmi_config.h goto missing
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
