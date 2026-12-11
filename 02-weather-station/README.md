# 02 — Weather station (DHT11 + I2C LCD)

A small weather station on Arduino Uno R3: a DHT11 sensor measures temperature and humidity, the values are shown on a 16×2 I2C LCD every 2 seconds, and a green LED lights up as an alert when the temperature goes above 27 °C.

![Demo — warming the sensor by hand, the LED turns on above 27 °C](demo.gif)

![Alert on — 27.6 °C, LED lit](alert-on.jpg)

![Top view — 26.7 °C, LED off](circuit-top.jpg)

▶️ **[Interactive simulation](https://ycen19.github.io/arduino-projects/02-weather-station/simulation.html)** — try the circuit in your browser (interface in French).

## Features
- Temperature (°C, 1 decimal) and humidity (%) on a 16×2 LCD over I2C
- Custom `°` character drawn with `createChar()`
- Non-blocking refresh every 2 s with `millis()` (no `delay()`)
- Sensor error handling with `isnan()` — shows `Erreur DHT11 !` on the LCD
- Threshold alert: LED on when T > 27 °C

## Hardware
- Arduino Uno R3
- DHT11 module (3 pins: S, +, −)
- 16×2 LCD (1602A) + PCF8574 I2C backpack (address `0x27`)
- 1 LED + 220 Ω resistor
- Breadboard and jumper wires

## Wiring
| Component | Pin |
|-----------|-----|
| LCD I2C — GND / VCC | GND / 5V |
| LCD I2C — SDA / SCL | A4 / A5 |
| DHT11 — S (signal) | D7 |
| DHT11 — + (middle) / − | 5V / GND |
| Alert LED | D8 → 220 Ω → LED anode (long leg), cathode → GND |

## Code
See [`02-weather-station.ino`](02-weather-station.ino).
Libraries (Arduino Library Manager): **LiquidCrystal_I2C** (Frank de Brabander) and **DHT sensor library** (Adafruit).
Select **Arduino Uno**, upload, and the values appear on the LCD.

## What I learned
- Using libraries with `#include`
- I2C bus: two wires (SDA/SCL) and a device address — found with an I2C scanner
- Reading a digital sensor, and why it imposes its own pace (DHT11 ≈ 1 reading/s)
- Checking invalid readings with `isnan()` and leaving `loop()` early with `return`
- Variable scope: a variable declared inside a block only exists in that block
- Custom LCD characters: each row of the 5×8 matrix is a byte (1 = pixel on)
- Debugging real hardware: wrong sensor pin gave `nan`, unsoldered backpack gave a flickering screen (fixed by soldering)
