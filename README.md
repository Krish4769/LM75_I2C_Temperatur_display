# I2C Temperature Tracker (Arduino)
## Overview
Arduino-based temperature monitoring system using the LM75 digital sensor and an I2C LCD. This project tracks live data, minimum/maximum peaks, and calculates the average temperature over time, all accessible via a physical push-button interface.

## Features
- Real-time Monitoring:Accurate Celsius readings from the LM75 sensor.
- Multi-Mode Display:Cycle through Live, Min, Max, and Average modes using a single button.
- I2C Efficiency:Uses only two wires (SDA/SCL) for both the sensor and the display.
- Debounced Input:Clean mode switching logic to prevent accidental skips.

## Hardware Required
- Arduino Board(Uno, Nano, Mega, etc.)
- LM75 Digital Temperature Sensor
- 16x2 LCD Display with I2C Backpack
- Push Button
- Jumper Wires & Breadboard

## Wiring Diagram
| Component | Arduino Pin | Note |
| :--- | :--- | :--- |
| LCD SDA | A4 | I2C Data |
| LCD SCL | A5 | I2C Clock |
| LM75 SDA | A4 | Connected in parallel |
| LM75 SCL | A5 | Connected in parallel |
| Button | D2 | One leg to D2, other to GND |
| VCC/GND | 5V / GND | Power supply for all components |

## Software Setup
1.  Libraries: Install the following via the Arduino Library Manager:
    `Wire.h` (Built-in)
    `LiquidCrystal_I2C` by Frank de Brabander
2.  Configuration:The default LM75 address is `0x48`.
    The default LCD address is `0x27`.
    If your display remains blank, use an I2C Scanner sketch to verify addresses.

## Usage
Power on: The device shows an initialisation screen and then enters "Live Mode".
Switching Modes: Press the button on Pin 2 to cycle through:
    1.  LIVE: Current real-time temperature.
    2.  MINIMUM: The lowest recorded temperature since boot.
    3.  MAXIMUM: The highest recorded temperature since boot.
    4.  AVERAGE: The mean temperature calculated from all samples.

---
## Repository Contents
- `i2c_Temp_btn.ino` — Arduino source code

