/*
  Projet 5 - Console de commandes serie
  Arduino Uno R3 - 9600 bauds

  CABLAGE :
  - LED      : pin 7 -> resistance 220 ohms -> LED -> GND
  - Buzzer   : pin 3 (+), GND (-)
  - Servo SG90 : marron -> GND, rouge -> 5V, orange -> pin 9
  - LCD I2C (0x27) : GND -> GND, VCC -> 5V, SDA -> A4, SCL -> A5

  COMMANDES (plusieurs possibles, separees par ;) :
  LED ON | LED OFF | SERVO x (0-180) | BIP | BLINK n (1-20) | STATUS | HELP
  Exemple : LED ON;SERVO 90;BIP
*/

#include <Servo.h>
#include <LiquidCrystal_I2C.h>

Servo s;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int led = 7;
const int buzzer = 3;
bool ledAllumee = false;
int angleServo = 90;
int changementsRestants = 0;
unsigned long dernierBlink = 0;

void setup() {
  Serial.begin(9600);
  s.attach(9);
  s.write(90);
  lcd.init();
  lcd.backlight();
  lcd.print("Pret !");
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  Serial.println("Arduino pret. Tape quelque chose !");
}

void loop() {
  if (Serial.available()) {
    String ligne = Serial.readStringUntil('\n');
    ligne.trim();
    ligne.toUpperCase();
    lcd.clear();
    lcd.print(ligne.substring(0, 16));
    if (ligne.length() > 16) {
      lcd.setCursor(0, 1);
      lcd.print(ligne.substring(16, 32));
    }

    int debut = 0;
    while (debut < ligne.length()) {
      int pv = ligne.indexOf(';', debut);  // position du prochain ;
      if (pv == -1) pv = ligne.length();   // plus de ; -> jusqu'au bout
      String cmd = ligne.substring(debut, pv);
      cmd.trim();
      if (cmd.length() > 0) executerCommande(cmd);
      debut = pv + 1;  // on repart après le ;
    }
  }
  gererBlink();
}

// ----- Fonctions -----

void allumerLed(bool allumer) {
  digitalWrite(led, allumer);
  ledAllumee = allumer;
  Serial.println(allumer ? "LED allumee" : "LED eteinte");
}

void commandeServo(String cmd) {
  int angle = cmd.substring(6).toInt();
  if (angle < 0 || angle > 180) {
    Serial.println("Erreur : angle impossible !");
    Serial.println("L'angle doit etre entre 0 et 180 deg.");
  } else {
    s.write(angle);
    angleServo = angle;
    Serial.print("Servo a ");
    Serial.print(angle);
    Serial.println(" deg");
  }
}

void commandeBip() {
  tone(buzzer, 1000, 300);
  Serial.println("Bip !");
}

void afficherStatus() {
  Serial.print("LED : ");
  Serial.println(ledAllumee ? "ON" : "OFF");
  Serial.print("Servo : ");
  Serial.print(angleServo);
  Serial.println(" deg");
}

void afficherAide() {
  Serial.println("----- Commandes disponibles -----");
  Serial.println("LED ON    : allume la LED");
  Serial.println("LED OFF   : eteint la LED");
  Serial.println("SERVO x   : servo a x deg (0 a 180)");
  Serial.println("BIP       : petit bip du buzzer");
  Serial.println("HELP      : affiche cette aide");
  Serial.println("STATUS    : etat de la LED et du servo");
  Serial.println("BLINK n   : clignote n fois (1 a 20)");
}

void commandeBlink(String cmd) {
  int n = cmd.substring(6).toInt();
  if (n < 1 || n > 20) {
    Serial.println("Erreur : BLINK entre 1 et 20");
  } else {
    changementsRestants = n * 2;
    Serial.print("Clignote ");
    Serial.print(n);
    Serial.println(" fois");
  }
}

void gererBlink() {
  if (changementsRestants > 0 && millis() - dernierBlink >= 250) {
    dernierBlink = millis();
    ledAllumee = !ledAllumee;
    digitalWrite(led, ledAllumee);
    changementsRestants--;
  }
}

void executerCommande(String cmd) {
  if (cmd == "LED ON") allumerLed(true);
  else if (cmd == "LED OFF") allumerLed(false);
  else if (cmd.startsWith("SERVO ")) commandeServo(cmd);
  else if (cmd == "BIP") commandeBip();
  else if (cmd == "STATUS") afficherStatus();
  else if (cmd == "HELP") afficherAide();
  else if (cmd.startsWith("BLINK ")) commandeBlink(cmd);
  else Serial.println("Commande inconnue (tape HELP)");
}
