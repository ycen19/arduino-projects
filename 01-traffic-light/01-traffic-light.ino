// Feu tricolore + bouton piéton — non bloquant (millis)
const byte PIN_ROUGE = 9, PIN_ORANGE = 8, PIN_VERT = 10;
const byte PIN_BOUTON = 2, PIN_BUZZER = 6;
const byte PIN_PIETON = 11;

const unsigned long VERT_MIN     = 5000; // vert minimum pour les voitures
const unsigned long DUREE_ORANGE = 2000;
const unsigned long DUREE_PIETON = 6000;
const unsigned long ANTI_REBOND  = 50;

enum Etat { VERT, ORANGE, ROUGE };
Etat etat = VERT;
unsigned long debutEtat = 0;
bool demandePieton = false;

void allumer(bool r, bool o, bool v) {
  digitalWrite(PIN_ROUGE, r);
  digitalWrite(PIN_ORANGE, o);
  digitalWrite(PIN_VERT, v);
}

void changerEtat(Etat nouvel) {
  etat = nouvel;
  debutEtat = millis();
  switch (etat) {
    case VERT:   allumer(LOW, LOW, HIGH); digitalWrite(PIN_PIETON, LOW); Serial.println("VERT");   break;
    case ORANGE: allumer(LOW, HIGH, LOW); digitalWrite(PIN_PIETON, LOW); Serial.println("ORANGE"); demandePieton = false; break;
    case ROUGE:  allumer(HIGH, LOW, LOW); digitalWrite(PIN_PIETON, HIGH); Serial.println("ROUGE");  break;
  }
}

void lireBouton() {
  static bool derniereLecture = HIGH, lectureStable = HIGH;
  static unsigned long tChangement = 0;
  bool lecture = digitalRead(PIN_BOUTON);
  if (lecture != derniereLecture) { tChangement = millis(); derniereLecture = lecture; }
  if (millis() - tChangement > ANTI_REBOND && lecture != lectureStable) {
    lectureStable = lecture;
    if (lectureStable == LOW) { demandePieton = true; Serial.println("Demande pieton"); }
  }
}

void gererBuzzer(bool actif) {
  static bool sonActuel = false;
  if (actif != sonActuel) {
    sonActuel = actif;
    if (actif) tone(PIN_BUZZER, 1000); else noTone(PIN_BUZZER);
  }
}

void setup() {
  pinMode(PIN_ROUGE, OUTPUT); pinMode(PIN_ORANGE, OUTPUT); pinMode(PIN_VERT, OUTPUT);
  pinMode(PIN_BOUTON, INPUT_PULLUP); pinMode(PIN_PIETON, OUTPUT);
  Serial.begin(9600);
  changerEtat(VERT);
}

void loop() {
  lireBouton();
  static unsigned long dernierReste = 0;
  unsigned long t = millis() - debutEtat;

  switch (etat) {
    case VERT:
      if (demandePieton && t >= VERT_MIN) changerEtat(ORANGE);
      break;
    case ORANGE:
      if (t >= DUREE_ORANGE) changerEtat(ROUGE);
      break;
    case ROUGE: {
      if (t >= DUREE_PIETON) { gererBuzzer(false); changerEtat(VERT); break; }

      gererBuzzer((t / 250) % 2 == 0);   // bip toutes les 250 ms
      if (t >= DUREE_PIETON - 2000) {
        digitalWrite(PIN_PIETON, (t / 250) % 2 == 0);
      }

      unsigned long reste = (DUREE_PIETON - t) / 1000 + 1;
      if (reste != dernierReste) {
        Serial.print("Reste ");
        Serial.print(reste);
        Serial.println(" s");
        dernierReste = reste;
      }
      break;
    }
  }
}
