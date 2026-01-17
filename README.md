# ESPEasySlaves

Arduino (AVR/ATTiny/STM32) based slave projects for ESP Easy

## STM32 - Bluepill - STM32F103c8

This firmware turns the Bluepill into an I/O extender via I2C.

### I2C Configuration
*   **Address:** `0x7f`
*   **Pins:** SCL=`PB6`, SDA=`PB7`

### Pin Mapping

| Index | STM32 Pin | Type | Notes |
| :---: | :--- | :--- | :--- |
| 0 | PA8 | Digital | |
| 1 | PA9 | Digital | |
| 2 | PA10 | Digital | |
| 3 | PB5 | Digital | |
| 4 | PB8 | Digital | |
| 5 | PB9 | Digital | |
| 6 | PB10 | Digital | |
| 7 | PB11 | Digital | |
| 8 | PB12 | Digital | |
| 9 | PB13 | Digital | |
| 10 | PB14 | Digital | |
| 11 | PB15 | Digital | |
| 12 | PA15 | Digital | JTAG |
| 13 | PB3 | Digital | JTAG |
| 14 | PB4 | Digital | JTAG |
| 15 | PC13 | Digital | LED Onboard |
| 16 | PA0 | Digital | *Restricted to Digital (see note)* |
| 17 | PA1 | Digital | *Restricted to Digital (see note)* |
| 18 | PA2 | Digital | *Restricted to Digital (see note)* |
| 19 | PA3 | Digital | *Restricted to Digital (see note)* |
| 20 | PA4 | Analog/Digital | |
| 21 | PA5 | Analog/Digital | |
| 22 | PA6 | Analog/Digital | |
| 23 | PA7 | Analog/Digital | |
| 24 | PB0 | Analog/Digital | |
| 25 | PB1 | Analog/Digital | |

> **Note:** Due to the current firmware logic, the `CMD_ANALOG_READ` command is only processed for indices >= 20. Therefore, PA0-PA3 work only as Digital I/O in this mapping.
