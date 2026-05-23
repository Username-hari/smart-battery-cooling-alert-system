# Smart Battery Temperature & Cooling Alert System

A battery overheating protection system built using ESP32 and LM35 temperature sensor.

## Overview

This system continuously monitors battery temperature in real time. Based on the temperature reading, it automatically controls a cooling fan using PWM and triggers a buzzer alert when the battery reaches critical temperature levels. Live readings are displayed on an OLED screen.

## Hardware

| Component | Quantity |
|-----------|----------|
| ESP32 Dev Board | 1 |
| LM35 Temperature Sensor | 1 |
| DC Cooling Fan | 1 |
| NPN Transistor (BC547) | 1 |
| Buzzer | 1 |
| OLED Display (SSD1306 128x64) | 1 |
| Resistor 1kΩ | 1 |
| Breadboard + Jumper Wires | - |

## Pin Configuration

| ESP32 Pin | Component |
|-----------|-----------|
| GPIO 34 | LM35 Output |
| GPIO 25 | Fan (via transistor) |
| GPIO 26 | Buzzer |
| GPIO 21 | OLED SDA |
| GPIO 22 | OLED SCL |

## Temperature Thresholds

| Range | Status | Action |
|-------|--------|--------|
| Below 45°C | Normal | Fan OFF |
| 45°C – 55°C | Warning | Fan 70% PWM |
| Above 55°C | Critical | Fan 100% + Buzzer ON |

## Libraries Required

Install these from Arduino IDE Library Manager:

- `Adafruit SSD1306`
- `Adafruit GFX Library`

## How to Flash

1. Open `main.ino` in Arduino IDE
2. Select board: `ESP32 Dev Module`
3. Select the correct COM port
4. Click Upload

## Tech Stack

`Embedded C` `ESP32` `ADC` `PWM` `GPIO` `I2C` `Arduino IDE`
