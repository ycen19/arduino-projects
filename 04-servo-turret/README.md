# 04 — Servo radar turret (SG90 + HC-SR04 + I2C LCD)

A mini radar turret on Arduino Uno R3: an HC-SR04 ultrasonic sensor is mounted on an SG90 servo. In **manual** mode the servo follows a potentiometer; in **auto** mode it sweeps 0–180° on its own. A push button switches between the two modes, a 16×2 I2C LCD shows the angle and the mode, and an LED + buzzer raise an alert when an object comes closer than 20 cm.

![Demo — a hand approaches the sensor: the alert LED lights up and the buzzer sounds](demo.gif)

![Circuit — servo turret with HC-SR04, LCD showing angle and mode](circuit.jpg)

## Features
- Servo control with the `Servo` library (`attach`, `write`)
- Manual mode: potentiometer read with `analogRead()` (0–1023) and converted to 0–180° with `map()`
- Anti-jitter: the servo is only updated when the angle changes by more than 2°
- Auto mode: non-blocking 0–180° sweep with `millis()` (1° every 25 ms, direction reversed at the ends)
- Debounced push button (`INPUT_PULLUP`, edge detection) to toggle MANUAL / AUTO
- Angle and mode on a 16×2 I2C LCD, refreshed every 200 ms
- Distance measured every 100 ms with `pulseIn()` (30 ms timeout), printed with the angle in the Serial Monitor
- Alert LED + 1 kHz tone when 0 < distance < 20 cm (a failed measurement returns 0 and is ignored)

## Hardware
- Arduino Uno R3
- SG90 micro servo
- HC-SR04 ultrasonic sensor (mounted on the servo horn)
- 10 kΩ potentiometer
- Push button
- LED + 220 Ω resistor
- Buzzer
- 16×2 LCD (1602A) + PCF8574 I2C backpack (address `0x27`)
- Breadboard and jumper wires

## Wiring
| Component | Pin |
|-----------|-----|
| Servo SG90 — brown / red / orange | GND / 5V / D9 |
| Potentiometer — outer pins / wiper | 5V and GND / A0 |
| Push button (diagonal legs) | D2 and GND |
| HC-SR04 — VCC / GND | 5V / GND |
| HC-SR04 — Trig / Echo | D11 / D12 |
| Alert LED (+ 220 Ω) | D7 |
| Buzzer | D3 |
| LCD I2C — GND / VCC | GND / 5V |
| LCD I2C — SDA / SCL | A4 / A5 |

5V and GND are shared through the breadboard power rails.

## Code
See [`04-servo-turret.ino`](04-servo-turret.ino).
Libraries: **Servo** (built into the Arduino IDE) and **LiquidCrystal_I2C** (Frank de Brabander, Library Manager).
Select **Arduino Uno**, upload, turn the potentiometer, then press the button to switch to auto mode.

## What I learned
- A servo angle is set with `write(angle)`; a short delay or timer step is needed for the motor to keep up
- `analogRead()` returns 0–1023 (10-bit ADC), unlike `analogWrite()` which takes 0–255
- `map()` converts one range into another (512 → 90°)
- Analog readings jitter slightly: a dead band (> 2°) keeps the servo still
- Non-blocking timing with several independent `millis()` timers (sweep, LCD, measurement, debounce)
- Edge detection on a button (`etat != dernierEtat`) to toggle a mode only once per press
- Variable scope: a value must be stored in a variable (`float distance`) before it can be reused
- A `pulseIn()` result of 0 means "no echo", not "touching the sensor", so it must be filtered out
