# 03 — Parking sensor (HC-SR04 + LEDs + buzzer + I2C LCD)

A car-style parking sensor on Arduino Uno R3: an HC-SR04 ultrasonic sensor measures the distance to an obstacle, three LEDs show the zone (green / yellow / red), a buzzer beeps faster and faster as the obstacle gets closer, and a 16×2 I2C LCD displays the distance in centimetres.

![Demo — moving a hand towards the sensor: distance drops, LEDs go green → yellow → red](demo.gif)

![Circuit — 25 cm, yellow LED on](circuit.jpg)

## Features
- Distance measurement with `pulseIn()` and the speed of sound (`duration × 0.0343 / 2`)
- Out-of-range filtering (`pulseIn` timeout + > 400 cm) — shows `Hors de portee`
- 3 zones: green ≥ 30 cm, yellow 10–30 cm, red < 10 cm
- Non-blocking beeps with `millis()`: beep interval mapped from 800 ms (50 cm) to 100 ms (2 cm) with `map()`
- Continuous tone under 5 cm, kept even in the sensor's blind zone (< 2 cm)
- Live distance on a 16×2 I2C LCD

## Hardware
- Arduino Uno R3
- HC-SR04 ultrasonic sensor
- 3 LEDs (green, yellow, red) + 3 × 220 Ω resistors
- Active/passive buzzer
- 16×2 LCD (1602A) + PCF8574 I2C backpack (address `0x27`)
- Breadboard and jumper wires

## Wiring
| Component | Pin |
|-----------|-----|
| HC-SR04 — VCC / GND | 5V / GND |
| HC-SR04 — Trig / Echo | D9 / D10 |
| Green / yellow / red LED (+ 220 Ω) | D5 / D6 / D7 |
| Buzzer | D3 |
| LCD I2C — GND / VCC | GND / 5V |
| LCD I2C — SDA / SCL | A4 / A5 |

5V and GND are shared through the breadboard power rails.

## Code
See [`03-parking-sensor.ino`](03-parking-sensor.ino).
Library (Arduino Library Manager): **LiquidCrystal_I2C** (Frank de Brabander).
Select **Arduino Uno**, upload, and move an object in front of the sensor.

## What I learned
- How an ultrasonic sensor works: trigger pulse, echo time, divide by 2 for the round trip
- Starting the trigger from a clean `LOW` to get a sharp rising edge
- `pulseIn()` timeout to avoid blocking and to detect "no echo"
- `tone()` / `noTone()` and frequency (higher frequency = higher pitch)
- `map()` to convert a distance into a beep interval
- Global vs local variables (`dernierBip` must survive between `loop()` calls)
- Instruction order matters: LCD writes over I2C are slow, so turning LEDs off before them made the LEDs flicker
- LCD only overwrites, never clears: trailing spaces erase leftovers of a longer previous text
