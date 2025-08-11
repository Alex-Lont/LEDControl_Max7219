# LEDControl_max7219

A Particle library for LEDControl_max7219

## Overview

This project demonstrates how to control a **MAX7219/MAX7221 7-segment LED display** using a Particle device.  
It supports both **Hardware SPI** (for high-speed operation) and **Software SPI** (so you can use *any* pins for DIN and CLK).

## Features

- **Auto-SPI Mode**:
  - **Hardware SPI** if `DATA_PIN` and `CLK_PIN` are set to `0` (uses D11 for MOSI and D13 for SCK on most Particle boards).
  - **Software SPI** if you specify custom pins for `DATA_PIN` and `CLK_PIN`.
- Controls up to 8 cascaded MAX7219/MAX7221 chips.
- Functions to display numbers, digits, and clear the display.

## Hardware Connections

| MAX7219 Pin | Particle Pin (Hardware SPI) | Particle Pin (Software SPI Example) |
|-------------|-----------------------------|--------------------------------------|
| DIN         | D11                         | Any GPIO (e.g., D2)                  |
| CLK         | D13                         | Any GPIO (e.g., D3)                  |
| CS (LOAD)   | A2                          | A2                                   |
| VCC         | 5V                          | 5V                                   |
| GND         | GND                         | GND                                  |

**Note:**  
The MAX7219 is a **5V chip**. Recommended to use a **logic level shifter**.  
However, testing shows it can work with **5V Vcc** and direct connection to Particle SPI pins (3.3V logic).  
But according to the datasheet.

- Logic High Input Voltage (**VIH**): 3.5 V
- Logic Low Input Voltage (**VIL**): 0.8 V
