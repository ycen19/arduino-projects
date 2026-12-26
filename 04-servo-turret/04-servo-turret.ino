/*
  Projet 4 - Tourelle radar (servo + HC-SR04)
  -------------------------------------------
  Câblage :
  - Servo SG90 : marron -> GND, rouge -> 5V, orange -> pin 9
  - Potentiomètre : bords -> 5V et GND, milieu -> A0
  - Bouton (mode manuel/auto) : pin 2 et GND (pattes en diagonale, INPUT_PULLUP)
  - HC-SR04 : VCC -> 5V, Trig -> pin 11, Echo -> pin 12, GND -> GND
  - LCD I2C (0x27) : GND, VCC -> 5V, SDA -> A4, SCL -> A5
  - LED d'alerte (verte) : pin 7 -> résistance 220 ohms -> LED (+), LED (-) -> GND
  - Buzzer : (+) -> pin 3, (-) -> GND

  Fonctionnement :
  - Mode MANUEL : le servo suit le potentiomètre
  - Mode AUTO : balayage 0-180° avec millis()
  - Alerte LED + buzzer si un objet est à moins de 20 cm
*/

#include <Servo.h>
#include <LiquidCrystal_I2C.h>
Servo s;

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int bouton = 2;
bool modeAuto = false;
bool dernierEtat = HIGH;

int angleAuto = 90;
int pas = 1;
int dernierAngle = 90;

unsigned long dernierLcd = 0;
unsigned long dernierpas = 0;
unsigned long dernierChangement = 0;

const int Trig = 11;
const int Echo = 12;
unsigned long derniereMesure = 0;

const int LED = 7;
const int BUZZER = 3;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);
  lcd.init();
  lcd.backlight();
  pinMode(bouton, INPUT_PULLUP);
  s.attach(9);
  s.write(90);
  Serial.begin(9600);
}

void loop() {
  bool etat = digitalRead(bouton);
  if (etat != dernierEtat && millis() - dernierChangement > 50) {
    dernierChangement = millis();
    dernierEtat = etat;
    if (etat == LOW) {
      modeAuto = !modeAuto;
      dernierAngle = angleAuto;
      Serial.println(modeAuto ? "AUTO" : "MANUEL");
    }
  }
  if (modeAuto) {
    if (millis() - dernierpas >= 25) {
      dernierpas = millis();
      angleAuto += pas;
      if (angleAuto <= 0 || angleAuto >= 180) pas = -pas;
      s.write(angleAuto);
    }
  } else {
    int val = analogRead(A0);
    int angle = map(val, 0, 1023, 0, 180);
    if (abs(angle - dernierAngle) > 2) {
      s.write(angle);
      dernierAngle = angle;
    }
  }
  if (millis() - dernierLcd >= 200) {
    dernierLcd = millis();

    lcd.setCursor(0, 1);
    lcd.print(modeAuto ? "Mode:  AUTO " : "Mode: MANUEL");
    lcd.setCursor(0, 0);
    lcd.print("Angle : ");
    lcd.print(modeAuto ? angleAuto : dernierAngle);
    lcd.print(" deg   ");
  }
  if (millis() - derniereMesure >= 100) {
    derniereMesure = millis();

    digitalWrite(Trig, LOW);
    delayMicroseconds(2);
    digitalWrite(Trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(Trig, LOW);

    long duree = pulseIn(Echo, HIGH, 30000);
    float distance = duree * 0.0343 / 2;


    Serial.print("Angle : ");
    Serial.print(modeAuto ? angleAuto : dernierAngle);
    Serial.print(" | Distance : ");
    if (duree == 0) {
      Serial.println("Hors de portee");
    } else {
      Serial.print(distance);
      Serial.println(" cm");
    }

    if (distance > 0 && distance < 20) {
      digitalWrite(LED, HIGH);
      tone(BUZZER, 1000);
    } else {
      digitalWrite(LED, LOW);
      noTone(BUZZER);
    }
  }
}
