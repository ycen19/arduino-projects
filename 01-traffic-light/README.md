# 01 — Traffic light with pedestrian button

A non-blocking traffic light controller on Arduino Uno R3. A pedestrian presses a button, the request is remembered, and the light cycles to red once the green phase has lasted its minimum time.

![Demo](demo.gif)

![Circuit](circuit.jpg)

▶️ **[Interactive simulation](https://ycen19.github.io/arduino-projects/01-traffic-light/simulation.html)** — try the circuit in your browser (interface in French).

## Features
- State machine: `GREEN → ORANGE → RED`
- Non-blocking timing with `millis()` (no `delay()`)
- Push button on `INPUT_PULLUP` with software debouncing
- Pedestrian request is memorised; minimum green time 5 s
- Pedestrian LED (walk signal)
- Blinking during the last 2 seconds of a phase
- Countdown printed in the Serial Monitor

## Hardware
- Arduino Uno R3
- 4 LEDs (red, yellow, green, pedestrian) + 4 × 220 Ω resistors
- 1 push button
- 1 passive buzzer (optional — beeps while pedestrians cross)
- Breadboard and jumper wires

## Wiring
| Component | Pin |
|-----------|-----|
| Red LED | D9 |
| Yellow LED | D8 |
| Green LED | D10 |
| Pedestrian LED | D11 |
| Button (diagonally opposite leg to GND) | D2 (`INPUT_PULLUP`) |
| Passive buzzer (optional) | D6 |

Each LED: pin → 220 Ω → LED anode (long leg), cathode (short leg) → GND.

## Code
See [`01-traffic-light.ino`](01-traffic-light.ino). Open it in the Arduino IDE, select **Arduino Uno**, upload, and open the Serial Monitor at 9600 baud.

## What I learned
- An LED is a diode: polarity matters; Ohm's law gives the 220 Ω resistor
- Series circuits, common ground
- Pull-up resistors and inverted logic (pressed = `LOW`)
- `millis()`-based timing and `unsigned long` overflow
- `static` variables, `switch` / `break`, Serial debugging
