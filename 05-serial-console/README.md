# 05 — Serial command console (LED + servo + buzzer + I2C LCD)

A text command console on Arduino Uno R3: commands typed in the Serial Monitor control an LED, an SG90 servo and a buzzer. The last line received is shown on a 16×2 I2C LCD, and several commands can be sent at once, separated by `;`.

![Demo — "LED ON;SERVO 45;BIP" sent from the Serial Monitor: the LCD shows the line, the LED lights up](demo.gif)

![Circuit — LCD showing "Pret !", LED, buzzer and servo](circuit.jpg)

## Commands
| Command | Action |
|---------|--------|
| `LED ON` / `LED OFF` | Turn the LED on / off |
| `SERVO x` | Move the servo to x° (0–180, other values are rejected with an error) |
| `BIP` | Short 1 kHz beep |
| `BLINK n` | Blink the LED n times (1–20), non-blocking |
| `STATUS` | Print the LED state and the servo angle |
| `HELP` | List all commands |

Commands are case-insensitive and can be chained: `LED ON;SERVO 90;BIP`.
Serial Monitor: **9600 baud**, line ending **Newline**.

## Features
- Line reading with `Serial.available()` + `readStringUntil('\n')`, cleaned with `trim()` and `toUpperCase()`
- Parameter parsing with `startsWith()`, `substring()` and `toInt()`, with range checks and error messages
- Multi-command frames: the line is split on `;` with `indexOf()` (returns -1 when no separator is left)
- Non-blocking blink with `millis()` (n × 2 state changes, 250 ms apart)
- State kept in global variables for `STATUS`
- Last line shown on the LCD over 2 lines (16 + 16 characters)
- Code split into one function per command, `loop()` only dispatches

## Hardware
- Arduino Uno R3
- LED + 220 Ω resistor
- Buzzer
- SG90 micro servo
- 16×2 LCD (1602A) + PCF8574 I2C backpack (address `0x27`)
- Breadboard and jumper wires

## Wiring
| Component | Pin |
|-----------|-----|
| LED (+ 220 Ω) | D7 |
| Buzzer | D3 |
| Servo SG90 — brown / red / orange | GND / 5V / D9 |
| LCD I2C — GND / VCC | GND / 5V |
| LCD I2C — SDA / SCL | A4 / A5 |

## Code
See [`05-serial-console.ino`](05-serial-console.ino).
Libraries: **Servo** (built into the Arduino IDE) and **LiquidCrystal_I2C** (Frank de Brabander, Library Manager).

## What I learned
- How a microcontroller receives text over UART, one line at a time
- Parsing a text frame: cleaning, comparing, extracting a number from a string
- `toInt()` returns 0 when the text is not a number, so input must be validated
- String positions start at 0, so "not found" is -1
- Name case matters in C++ (`led` ≠ `LED`)
- Splitting code into functions and passing a local variable as a parameter (scope)
- The Arduino IDE generates function prototypes automatically; plain C++ needs them declared before use
