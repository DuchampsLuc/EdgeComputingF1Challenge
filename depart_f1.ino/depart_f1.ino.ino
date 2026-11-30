/*
 * F1 Reaction Challenge - depart F1 
 *
 * L'ecran affiche "READY?". Le joueur appuie sur le bouton, l'ecran affiche
 * "START", puis les feux s'allument et le depart commence. Le resultat
 * s'affiche a l'ecran et dans le moniteur serie (9600 bauds).
 */

#include <Wire.h>
#include <U8x8lib.h>

#define APPUI_NIVEAU_HAUT 1   // mettre 0 si le bouton donne LOW quand on appuie
#define ANTI_REBOND_MS    50
#define TEMPS_MAX_MS      1500

// Grove OLED 1.12" 96x96 V1.0 (SSD1327). U8x8 = texte seulement, tres peu de RAM.
U8X8_SSD1327_SEEED_96X96_HW_I2C ecran(/* reset=*/ U8X8_PIN_NONE);

volatile bool     appui = false;
volatile uint16_t ticksAppui = 0;
volatile uint32_t dernierFrontMs = 0;

// Bouton sur PCINT20 (D4) : on fige Timer1 des l'entree dans l'interruption.
ISR(PCINT2_vect) {
  uint16_t t1 = TCNT1;
  uint32_t t = millis();
  bool presse = ((PIND & (1 << PD4)) != 0) == (APPUI_NIVEAU_HAUT != 0);
  if (presse && (t - dernierFrontMs) > ANTI_REBOND_MS) {
    ticksAppui = t1;
    appui = true;
  }
  dernierFrontMs = t;
}

// Allume les n premiers feux : D2 (PD2), D5 (PD5), D6 (PD6), D7 (PD7), D8 (PB0).
void feux(uint8_t n) {
  PORTD &= ~((1 << PD2) | (1 << PD5) | (1 << PD6) | (1 << PD7));
  PORTB &= ~(1 << PB0);
  if (n >= 1) PORTD |= (1 << PD2);
  if (n >= 2) PORTD |= (1 << PD5);
  if (n >= 3) PORTD |= (1 << PD6);
  if (n >= 4) PORTD |= (1 << PD7);
  if (n >= 5) PORTB |= (1 << PB0);
}

// Attend ms millisecondes ; renvoie true si le bouton est appuye pendant l'attente.
bool attendreOuAppui(uint16_t ms) {
  uint32_t debut = millis();
  while (millis() - debut < ms) {
    if (appui) return true;
  }
  return false;
}

// Efface l'ecran et ecrit un mot en grand (2x), centre. 12 colonnes de 8 px.
void afficherGrand(const char *texte, uint8_t ligne) {
  ecran.clear();
  uint8_t col = (12 - 2 * strlen(texte)) / 2;
  ecran.draw2x2String(col, ligne, texte);
}

void setup() {
  Serial.begin(9600);
  DDRD |= (1 << PD2) | (1 << PD5) | (1 << PD6) | (1 << PD7);  // feux 1 a 4 en sortie
  DDRB |= (1 << PB0);                                           // feu 5 en sortie
  DDRD &= ~(1 << PD4);                                          // bouton en entree
  PCICR  |= (1 << PCIE2);                                       // interruptions PCINT16..23
  PCMSK2 |= (1 << PCINT20);                                     // seulement D4
  randomSeed(analogRead(A3));
  feux(0);

  ecran.begin();
  ecran.setFont(u8x8_font_chroma48medium8_r);
}

void loop() {
  // 1. Attente du joueur
  afficherGrand("READY?", 5);
  Serial.println(F("\nREADY? Appuie sur le bouton..."));
  appui = false;
  while (!appui) {}

  // 2. Le joueur a appuye : START
  afficherGrand("START", 5);
  delay(800);           // le temps de relacher le bouton et de lire START
  appui = false;

  // 3. Depart F1
  bool fauxDepart = false;
  for (uint8_t i = 1; i <= 5 && !fauxDepart; i++) {
    feux(i);
    if (attendreOuAppui(1000)) fauxDepart = true;
  }
  uint16_t delai = random(200, 3001);
  if (!fauxDepart && attendreOuAppui(delai)) fauxDepart = true;

  // 4. Resultat
  if (fauxDepart) {
    for (uint8_t j = 0; j < 3; j++) { feux(5); delay(150); feux(0); delay(150); }
    afficherGrand("FAUX", 3);
    ecran.draw2x2String(0, 6, "DEPART");
    Serial.println(F("FAUX DEPART !"));
  } else {
    noInterrupts();
    feux(0);                                // feux eteints...
    TCCR1A = 0;
    TCNT1 = 0;
    TCCR1B = (1 << CS12) | (1 << CS10);     // ...top chrono, 1 tick = 64 us
    appui = false;
    interrupts();

    uint32_t debut = millis();
    while (!appui && millis() - debut < TEMPS_MAX_MS) {}
    TCCR1B = 0;                             // arret du Timer1

    if (appui) {
      uint32_t ms = ((uint32_t)ticksAppui * 64UL) / 1000UL;
      char texte[7];
      snprintf(texte, sizeof(texte), "%lums", (unsigned long)ms);
      afficherGrand(texte, 5);
      Serial.print(F("Temps de reaction : "));
      Serial.print(ms);
      Serial.print(F(" ms (delai aleatoire : "));
      Serial.print(delai);
      Serial.println(F(" ms)"));
    } else {
      afficherGrand("TROP", 3);
      ecran.draw2x2String(0, 6, " LENT ");
      Serial.println(F("Pas de reaction"));
    }
  }
  delay(3000);
}