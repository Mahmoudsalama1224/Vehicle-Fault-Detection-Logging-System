# Vehicle Fault Detection and Logging System (VFDLS)

A dual-ECU embedded system built on two ATmega32 microcontrollers communicating over UART. The system monitors vehicle conditions, detects faults, and logs diagnostic trouble codes (DTCs).

## System Architecture

- **HMI ECU**: handles user interaction through a keypad and an LCD, and communicates with the Control ECU over UART.
- **Control ECU**: reads the sensors, detects faults, drives the DC motor, and stores DTC logs in an external EEPROM.

## Hardware Components

- 2 x ATmega32 (8 MHz)
- LM35 temperature sensor
- Ultrasonic sensor
- DC motor driven by PWM
- External EEPROM (I2C)
- 16x2 LCD
- Keypad

## Drivers and Features

- MCAL: GPIO, ADC, ICU, PWM, TWI (I2C), UART, Ti
