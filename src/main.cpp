#include <Arduino.h>
#include <FastLED.h>

// =====================================================
// Projet HORLOGE - Test logique QLOCKTWO en simulation
// ESP32 + FastLED + Wokwi
// Matrice 11 x 10 = 110 LEDs
// + 4 points de minutes = 114 LEDs
// =====================================================

#define LED_PIN 5
#define MATRIX_COLS 11
#define MATRIX_ROWS 10
#define GRID_LEDS 110
#define DOT_LEDS 4
#define NUM_LEDS 114

#define BTN_MIN1   13
#define BTN_MIN5   12
#define BTN_HOUR   14
#define BTN_BRIGHT 27
#define BTN_DEMO   26

CRGB leds[NUM_LEDS];

int currentHour = 7;
int currentMinute = 0;

uint8_t brightnessLevels[] = { 20, 50, 100, 180, 255 };
uint8_t brightnessIndex = 2;

bool demoMode = false;
unsigned long lastDemoStep = 0;
const unsigned long demoInterval = 1200;

void printDebug(int hour, int minute, int rounded5, int dots);

// Grille de test 11 x 10.
// Chaque ligne doit faire exactement 11 caractères.
//
// Ligne 0 : IL EST DEUX
// Ligne 1 : QUATRE TROIS
// Ligne 2 : NEUF UNE SEPT
// Ligne 3 : HUIT SIX CINQ
// Ligne 4 : MIDI DIX MINUIT
// Ligne 5 : ONZE HEURES
// Ligne 6 : MOINS LE DIX
// Ligne 7 : ET QUART
// Ligne 8 : VINGT CINQ
// Ligne 9 : DEMIE PASSE

const char* grid[MATRIX_ROWS] = {
  "ILNESTODEUX",
  "QUATRETROIS",
  "NEUFUNESEPT",
  "HUITSIXCINQ",
  "MIDIXMINUIT",
  "ONZEOHEURES",
  "MOINSLEDIXO",
  "ETRQUARTABC",
  "VINGTCINQXX",
  "DEMIEPASSEX"
};

// -----------------------------------------------------
// Mapping physique
// Ici : matrice progressive, ligne par ligne,
// gauche vers droite.
// Si tu passes plus tard en câblage serpentin réel,
// on changera uniquement cette fonction.
// -----------------------------------------------------

int xyToIndex(int row, int col) {
  return row * MATRIX_COLS + col;
}

void clearAll() {
  fill_solid(leds, NUM_LEDS, CRGB::Black);
}

void addWord(int row, int startCol, int length, CRGB color = CRGB::White) {
  for (int i = 0; i < length; i++) {
    int col = startCol + i;
    if (row >= 0 && row < MATRIX_ROWS && col >= 0 && col < MATRIX_COLS) {
      leds[xyToIndex(row, col)] = color;
    }
  }
}

void addDots(int count) {
  // LEDs 110 à 113 = 4 points de minutes
  for (int i = 0; i < DOT_LEDS; i++) {
    leds[GRID_LEDS + i] = (i < count) ? CRGB::White : CRGB::Black;
  }
}

// -----------------------------------------------------
// Mots fixes
// -----------------------------------------------------

void wordIlEst() {
  addWord(0, 0, 2); // IL
  addWord(0, 3, 3); // EST
}

void wordHeures() {
  addWord(5, 6, 5); // HEURES
}

void wordEt() {
  addWord(7, 0, 2); // ET
}

void wordMoins() {
  addWord(6, 0, 5); // MOINS
}

void wordLe() {
  addWord(6, 5, 2); // LE
}

void wordCinqMinute() {
  addWord(8, 5, 4); // CINQ
}

void wordDixMinute() {
  addWord(6, 7, 3); // DIX
}

void wordQuart() {
  addWord(7, 3, 5); // QUART
}

void wordVingt() {
  addWord(8, 0, 5); // VINGT
}

void wordDemie() {
  addWord(9, 0, 5); // DEMIE
}

// -----------------------------------------------------
// Heures
// -----------------------------------------------------

void addHourWord(int hour24) {
  int h = hour24 % 24;

  if (h == 0) {
    addWord(4, 5, 6); // MINUIT
    return;
  }

  if (h == 12) {
    addWord(4, 0, 4); // MIDI
    return;
  }

  int h12 = h % 12;
  if (h12 == 0) h12 = 12;

  switch (h12) {
    case 1:
      addWord(2, 4, 3); // UNE
      break;
    case 2:
      addWord(0, 7, 4); // DEUX
      break;
    case 3:
      addWord(1, 6, 5); // TROIS
      break;
    case 4:
      addWord(1, 0, 6); // QUATRE
      break;
    case 5:
      addWord(3, 7, 4); // CINQ
      break;
    case 6:
      addWord(3, 4, 3); // SIX
      break;
    case 7:
      addWord(2, 7, 4); // SEPT
      break;
    case 8:
      addWord(3, 0, 4); // HUIT
      break;
    case 9:
      addWord(2, 0, 4); // NEUF
      break;
    case 10:
      addWord(4, 2, 3); // DIX
      break;
    case 11:
      addWord(5, 0, 4); // ONZE
      break;
    case 12:
      addWord(4, 0, 4); // MIDI
      break;
  }

  if (h != 0 && h != 12) {
    wordHeures();
  }
}

// -----------------------------------------------------
// Affichage de l'heure en français par pas de 5 min
// -----------------------------------------------------

void displayTimeInWords(int hour, int minute) {
  clearAll();

  wordIlEst();

  int rounded5 = (minute / 5) * 5;
  int dots = minute % 5;

  bool useNextHour = rounded5 > 30;
  int displayedHour = useNextHour ? (hour + 1) % 24 : hour;

  addHourWord(displayedHour);

  switch (rounded5) {
    case 0:
      break;

    case 5:
      wordCinqMinute();
      break;

    case 10:
      wordDixMinute();
      break;

    case 15:
      wordEt();
      wordQuart();
      break;

    case 20:
      wordVingt();
      break;

    case 25:
      wordVingt();
      wordCinqMinute();
      break;

    case 30:
      wordEt();
      wordDemie();
      break;

    case 35:
      wordMoins();
      wordVingt();
      wordCinqMinute();
      break;

    case 40:
      wordMoins();
      wordVingt();
      break;

    case 45:
      wordMoins();
      wordLe();
      wordQuart();
      break;

    case 50:
      wordMoins();
      wordDixMinute();
      break;

    case 55:
      wordMoins();
      wordCinqMinute();
      break;
  }

  addDots(dots);
  FastLED.show();

  printDebug(hour, minute, rounded5, dots);
}

// -----------------------------------------------------
// Debug série : affiche la grille avec les LEDs actives
// -----------------------------------------------------

void printDebug(int hour, int minute, int rounded5, int dots) {
  Serial.println();
  Serial.println("=================================");
  Serial.printf("Heure testee : %02d:%02d\n", hour, minute);
  Serial.printf("Palier 5 min : %d / Points minutes : %d\n", rounded5, dots);
  Serial.println("---------------------------------");

  for (int row = 0; row < MATRIX_ROWS; row++) {
    for (int col = 0; col < MATRIX_COLS; col++) {
      int idx = xyToIndex(row, col);
      if (leds[idx]) {
        Serial.print(grid[row][col]);
      } else {
        Serial.print('.');
      }
    }
    Serial.println();
  }

  Serial.print("Points coins : ");
  for (int i = 0; i < DOT_LEDS; i++) {
    Serial.print(leds[GRID_LEDS + i] ? "● " : "○ ");
  }
  Serial.println();
}

// -----------------------------------------------------
// Boutons avec anti-rebond simple
// -----------------------------------------------------

bool wasPressed(uint8_t pin) {
  static unsigned long lastPressTime[40] = {0};

  if (digitalRead(pin) == LOW) {
    unsigned long now = millis();
    if (now - lastPressTime[pin] > 250) {
      lastPressTime[pin] = now;
      return true;
    }
  }

  return false;
}

void addMinutes(int value) {
  currentMinute += value;

  while (currentMinute >= 60) {
    currentMinute -= 60;
    currentHour = (currentHour + 1) % 24;
  }

  while (currentMinute < 0) {
    currentMinute += 60;
    currentHour = (currentHour + 23) % 24;
  }
}

void addHours(int value) {
  currentHour = (currentHour + value) % 24;
  if (currentHour < 0) currentHour += 24;
}

// -----------------------------------------------------
// Setup / Loop
// -----------------------------------------------------

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(BTN_MIN1, INPUT_PULLUP);
  pinMode(BTN_MIN5, INPUT_PULLUP);
  pinMode(BTN_HOUR, INPUT_PULLUP);
  pinMode(BTN_BRIGHT, INPUT_PULLUP);
  pinMode(BTN_DEMO, INPUT_PULLUP);

  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(brightnessLevels[brightnessIndex]);

  Serial.println("Projet HORLOGE - Test Wokwi / PlatformIO");
  Serial.println("Boutons : +1 min, +5 min, +1 h, luminosite, demo");

  displayTimeInWords(currentHour, currentMinute);
}

void loop() {
  bool changed = false;

  if (wasPressed(BTN_MIN1)) {
    demoMode = false;
    addMinutes(1);
    changed = true;
  }

  if (wasPressed(BTN_MIN5)) {
    demoMode = false;
    addMinutes(5);
    changed = true;
  }

  if (wasPressed(BTN_HOUR)) {
    demoMode = false;
    addHours(1);
    changed = true;
  }

  if (wasPressed(BTN_BRIGHT)) {
    brightnessIndex = (brightnessIndex + 1) % (sizeof(brightnessLevels) / sizeof(brightnessLevels[0]));
    FastLED.setBrightness(brightnessLevels[brightnessIndex]);
    changed = true;
    Serial.printf("Luminosite : %d\n", brightnessLevels[brightnessIndex]);
  }

  if (wasPressed(BTN_DEMO)) {
    demoMode = !demoMode;
    changed = true;
    Serial.printf("Mode demo : %s\n", demoMode ? "ON" : "OFF");
  }

  if (demoMode && millis() - lastDemoStep > demoInterval) {
    lastDemoStep = millis();
    addMinutes(5);
    changed = true;
  }

  if (changed) {
    displayTimeInWords(currentHour, currentMinute);
  }

  delay(10);
}