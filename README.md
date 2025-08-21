# SIMSecure Project 
# SIMSecure — Embedded SIM Card Firewall & SMS Authenticator

## Overview
SIMSecure is an embedded device that acts as a firewall for SMS-based commands, authenticating via OTP and whitelisting, targeting STM32F103 with SIM800L. It supports relay control and secure SMS processing.

## Build Instructions
- Install GNU ARM Toolchain: `sudo apt install gcc-arm-none-eabi`.
- Build: `make` (outputs build/simsecure.elf).
- Flash: Use ST-Link with `st-flash write build/simsecure.bin 0x8000000`.
- For PlatformIO: `pio run -t upload`.

## Wiring
- STM32 UART1 (PA9 TX, PA10 RX) to SIM800L RX/TX.
- I2C (PB6 SCL, PB7 SDA) to EEPROM.
- GPIO (e.g., PC13) for relay.
- Serial debug: USB-TTL on UART2.

## Usage
- Connect via `minicom -D /dev/ttyUSB0 -b 115200`.
- Test: Send SMS to SIM number; logs show processing.

## Portability
- ATmega328: Use SoftwareSerial for UART; adapt I2C in avr_stub.c.
- ESP32: Use HardwareSerial; ESP-IDF for I2C; higher baud rates possible.

See docs/ for more.