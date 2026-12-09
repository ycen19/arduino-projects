/*
  Station météo — Projet 2
  Affiche la température et l'humidité sur un LCD I2C,
  allume une LED si T > 27 °C.

  Câblage :
  LCD I2C : GND→GND, VCC→5V, SDA→A4, SCL→A5
  DHT11   : S→pin 7, + (milieu)→5V, −→GND
  LED     : pin 8 → résistance 220 Ω → patte longue LED, patte courte → GND
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(7, DHT11);
byte degre[8] = {
  0b00110,
  0b01001,
  0b01001,
  0b00110,
  0b00000,
  0b00000,
  0b00000,
  0b00000
};

unsigned long dernierTemps = 0;
const unsigned long INTERVALLE = 2000;

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, degre);
  pinMode(8, OUTPUT);
}

void loop() {
  if (millis() - dernierTemps >= INTERVALLE) {
    dernierTemps = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) {
      lcd.clear();
      lcd.print("Erreur DHT11 !");
      return;
    }
    if (t > 27 ) digitalWrite(8, HIGH);
    else  digitalWrite(8, LOW);
    lcd.clear();
    lcd.setCursor(0, 0); lcd.print("T: "); lcd.print(t,1);lcd.write(byte(0)) ;lcd.print("C");
    lcd.setCursor(0, 1); lcd.print("H: "); lcd.print(h,0); lcd.print(" %");
  }
}
