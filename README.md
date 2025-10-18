# I2C LCD Display on Raspberry Pi Zero (C++)

This project demonstrates how to use an I2C 20x4 LCD with a Raspberry Pi Zero using C++. It supports automatic word wrapping for text longer than 20 characters per line (without cutting words).

## 🧠 Features
- 20x4 LCD display support via I2C (PCF8574 backpack)
- Word wrapping without breaking words
- Auto overflow across 4 lines
- Simple C++ implementation with I2C interface

## ⚙️ Setup
1. **Enable I2C:**
   ```bash
   sudo raspi-config
   # Interfacing Options → I2C → Enable
   sudo apt update
   sudo apt install i2c-tools libi2c-dev
   sudo i2cdetect -y 1
   ```

2. **Clone & Build:**
   ```bash
   git clone https://github.com/abhishekdoo/i2c_lcd_rpi_cpp.git
   cd i2c_lcd_rpi_cpp
   mkdir build && cd build
   cmake ..
   make
   ```

3. **Run Example:**
   ```bash
   sudo ./i2c_lcd_rpi_cpp "Hi I am planning to play"
   ```

## 🪛 Wiring
| LCD Pin | Raspberry Pi Pin | Function |
|----------|------------------|-----------|
| GND      | Pin 6 (GND)      | Ground    |
| VCC      | Pin 2 (5V)       | Power     |
| SDA      | Pin 3 (GPIO 2)   | Data      |
| SCL      | Pin 5 (GPIO 3)   | Clock     |

## 🪪 License
Licensed under the Apache License, Version 2.0.
