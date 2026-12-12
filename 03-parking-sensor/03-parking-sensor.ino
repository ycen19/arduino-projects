/*
  Radar de recul - Arduino Uno R3
  HC-SR04 : VCC->5V, Trig->pin 9, Echo->pin 10, GND->GND
  LEDs (+ 220 ohms) : verte->pin 5, jaune->pin 6, rouge->pin 7
  Buzzer : pin 3
  LCD I2C (0x27) : GND, VCC->5V, SDA->A4, SCL->A5
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int Trig = 9;
const int Echo = 10;
unsigned long dernierBip = 0;
bool sonContinu = false;

void setup() {
  Serial.begin(9600);
  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(3, OUTPUT);
  tone(3, 1500, 300);
  lcd.init();
  lcd.backlight();
}

void loop() {
  digitalWrite(Trig, LOW);
  delayMicroseconds(2);
  digitalWrite(Trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trig, LOW);

  unsigned long duree = pulseIn(Echo, HIGH, 30000);
  float distance = duree * 0.0343 / 2;

  digitalWrite(5, LOW);
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);

  if (duree == 0 || distance > 400) {
    if (sonContinu) {
      digitalWrite(7, HIGH);
      tone(3, 1000);
      return;
    }
    Serial.println("Hors portee");
    digitalWrite(5, HIGH);
    noTone(3);
    sonContinu = false;
    lcd.setCursor(0, 0);
    lcd.print("Hors de portee  ");
  } else {
    Serial.print("Distance : ");
    Serial.print(distance, 1);
    Serial.println(" cm");

    if (distance < 10) {
      digitalWrite(7, HIGH);
    } else if (distance < 30) {
      digitalWrite(6, HIGH);
    } else {
      digitalWrite(5, HIGH);
    }

    lcd.setCursor(0, 0);
    lcd.print("Dist: ");
    lcd.print(distance, 0);
    lcd.print(" cm      ");

    if (distance < 5) {
      tone(3, 1000);
      sonContinu = true;
      return;
    }
    if (sonContinu) {
      noTone(3);
      sonContinu = false;
    }

    if (distance < 50) {
      int intervalle = map(distance, 2, 50, 100, 800);
      if (millis() - dernierBip >= intervalle) {
        tone(3, 1500, 50);
        dernierBip = millis();
      }
    }
  }

  delay(50);
}
