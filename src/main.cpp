#include <Arduino.h>
#include <FastLED.h>

// =====================================================
// Projet WordGlow / HORLOGE
// Test logique QLOCKTWO en simulation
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

// Déclaration anticipée pour éviter l’erreur de compilation
void printDebug(int hour, int minute, int rounded5, int dots);

// =====================================================
// Nouvelle grille complète avec les lettres ajoutées
// =====================================================
//
// Ligne 1  : ILCESTLDEUX
// Ligne 2  : QUATRETROIS
// Ligne 3  : NEUFUNESEPT
// Ligne 4  : HUITSIXCINQ
// Ligne 5  : MIDIXMINUIT
// Ligne 6  : ONZEBHEURES
// Ligne 7  : MOINSILEDIX
// Ligne 8  : ETTQUARTZOG
// Ligne 9  : VINGTCINQDU
// Ligne 10 : ETBDEMIEROE

const char* grid[MATRIX_ROWS] = {
  "ILCESTLDEUX",
  "QUATRETROIS",
  "NEUFUNESEPT",
  "HUITSIXCINQ",
  "MIDIXMINUIT",
  "ONZEBHEURES",
  "MOINSILEDIX",
  "ETTQUARTZOG",
  "VINGTCINQDU",
  "ETBDEMIEROE"
};

// =====================================================
// Mapping LED
// =====================================================
// Pour la simulation : ligne par ligne, gauche vers droite.
// Si ton câblage réel est en serpentin, on modifiera seulement
// cette fonction plus tard.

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

// Coordonnées humaines : ligne 1 à 10, colonne 1 à 11
void addCell(int row1, int col1, CRGB color = CRGB::White) {
  int row = row1 - 1;
  int col = col1 - 1;

  if (row >= 0 && row < MATRIX_ROWS && col >= 0 && col < MATRIX_COLS) {
    leds[xyToIndex(row, col)] = color;
  }
}

void addDots(int count) {
  // LEDs 110 à 113 = 4 points de minutes
  for (int i = 0; i < DOT_LEDS; i++) {
    leds[GRID_LEDS + i] = (i < count) ? CRGB::White : CRGB::Black;
  }
}

// =====================================================
// Easter eggs
// =====================================================
// IMPORTANT :
// Ces messages spéciaux s’affichent uniquement à l’heure pile.
// Exemple :
// 08:00 -> CAFE
// 08:01 -> IL EST HUIT HEURES + 1 point
// 08:07 -> IL EST HUIT HEURES CINQ + 2 points

bool displayEasterEggIfNeeded(int hour24, int minute) {
  if (minute != 0) {
    return false;
  }

  switch (hour24) {

    case 8:
      // CAFE
      addCell(1, 3);  // C
      addCell(2, 3);  // A
      addCell(3, 4);  // F
      addCell(3, 7);  // E
      return true;

    case 10:
      // CLOPE
      addCell(1, 3);   // C
      addCell(1, 7);   // L
      addCell(2, 9);   // O
      addCell(3, 10);  // P
      addCell(6, 10);  // E
      return true;

    case 12:
      // MIAM
      addCell(5, 6);   // M
      addCell(7, 6);   // I
      addCell(8, 6);   // A
      addCell(10, 6);  // M
      return true;

    case 14:
      // SIESTE
      addCell(2, 11);  // S
      addCell(4, 9);   // I
      addCell(6, 7);   // E
      addCell(7, 5);   // S
      addCell(8, 3);   // T
      addCell(10, 1);  // E
      return true;

    case 16:
      // TAZ
      addCell(8, 3);  // T
      addCell(8, 6);  // A
      addCell(8, 9);  // Z
      return true;

    case 18:
      // BIERE
      addCell(10, 3);   // B
      addCell(10, 7);   // I
      addCell(10, 8);   // E
      addCell(10, 9);   // R
      addCell(10, 11);  // E
      return true;

    case 20:
      // BOUBOURSSE
      addCell(10, 3);   // B
      addCell(10, 10);  // O
      addCell(9, 11);   // U
      addCell(6, 5);    // B
      addCell(6, 1);    // O
      addCell(5, 9);    // U
      addCell(2, 8);    // R
      addCell(4, 5);    // S
      addCell(1, 5);    // S
      addCell(1, 4);    // E
      return true;

    case 22:
      // BEDODO
      addCell(6, 5);    // B
      addCell(7, 8);    // E
      addCell(7, 9);    // D
      addCell(8, 10);   // O
      addCell(9, 10);   // D
      addCell(10, 10);  // O
      return true;

    default:
      return false;
  }
}

// =====================================================
// Mots fixes
// =====================================================

void wordIlEst() {
  addWord(0, 0, 2); // IL, ligne 1 colonnes 1-2
  addWord(0, 3, 3); // EST, ligne 1 colonnes 4-6
}

void wordHeures() {
  addWord(5, 6, 5); // HEURES, ligne 6 colonnes 7-11
}

void wordEtLigne8() {
  addWord(7, 0, 2); // ET, ligne 8 colonnes 1-2
}

void wordMoins() {
  addWord(6, 0, 5); // MOINS, ligne 7 colonnes 1-5
}

void wordLe() {
  addWord(6, 6, 2); // LE, ligne 7 colonnes 7-8
}

void wordCinqMinute() {
  addWord(8, 5, 4); // CINQ, ligne 9 colonnes 6-9
}

void wordDixMinute() {
  addWord(6, 8, 3); // DIX, ligne 7 colonnes 9-11
}

void wordQuart() {
  addWord(7, 3, 5); // QUART, ligne 8 colonnes 4-8
}

void wordVingt() {
  addWord(8, 0, 5); // VINGT, ligne 9 colonnes 1-5
}

void wordDemie() {
  addWord(9, 3, 5); // DEMIE, ligne 10 colonnes 4-8
}

// =====================================================
// Heures
// =====================================================

void addHourWord(int hour24) {
  int h = hour24 % 24;

  if (h == 0) {
    addWord(4, 5, 6); // MINUIT, ligne 5 colonnes 6-11
    return;
  }

  if (h == 12) {
    addWord(4, 0, 4); // MIDI, ligne 5 colonnes 1-4
    return;
  }

  int h12 = h % 12;
  if (h12 == 0) h12 = 12;

  switch (h12) {
    case 1:
      addWord(2, 4, 3); // UNE, ligne 3 colonnes 5-7
      break;

    case 2:
      addWord(0, 7, 4); // DEUX, ligne 1 colonnes 8-11
      break;

    case 3:
      addWord(1, 6, 5); // TROIS, ligne 2 colonnes 7-11
      break;

    case 4:
      addWord(1, 0, 6); // QUATRE, ligne 2 colonnes 1-6
      break;

    case 5:
      addWord(3, 7, 4); // CINQ, ligne 4 colonnes 8-11
      break;

    case 6:
      addWord(3, 4, 3); // SIX, ligne 4 colonnes 5-7
      break;

    case 7:
      addWord(2, 7, 4); // SEPT, ligne 3 colonnes 8-11
      break;

    case 8:
      addWord(3, 0, 4); // HUIT, ligne 4 colonnes 1-4
      break;

    case 9:
      addWord(2, 0, 4); // NEUF, ligne 3 colonnes 1-4
      break;

    case 10:
      addWord(4, 2, 3); // DIX, ligne 5 colonnes 3-5
      break;

    case 11:
      addWord(5, 0, 4); // ONZE, ligne 6 colonnes 1-4
      break;

    case 12:
      addWord(4, 0, 4); // MIDI
      break;
  }

  if (h != 0 && h != 12) {
    wordHeures();
  }
}

// =====================================================
// Affichage de l’heure en français
// =====================================================

void displayTimeInWords(int hour, int minute) {
  clearAll();

  int rounded5 = (minute / 5) * 5;
  int dots = minute % 5;

  // Easter egg uniquement à l’heure pile
  // Si un easter egg est affiché, on n’affiche PAS "IL EST..."
  if (displayEasterEggIfNeeded(hour, minute)) {
    addDots(0);
    FastLED.show();
    printDebug(hour, minute, rounded5, dots);
    return;
  }

  wordIlEst();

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
      wordEtLigne8();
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
      wordEtLigne8();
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

// =====================================================
// Debug série
// =====================================================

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

// =====================================================
// Boutons avec anti-rebond simple
// =====================================================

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

  if (currentHour < 0) {
    currentHour += 24;
  }
}

// =====================================================
// Setup / Loop
// =====================================================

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

  Serial.println("Projet WordGlow - Test Wokwi / PlatformIO");
  Serial.println("Boutons : +1 min, +5 min, +1 h, luminosite, demo");
  Serial.println("Easter eggs uniquement a l'heure pile : 08, 10, 12, 14, 16, 18, 20, 22");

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

    Serial.printf("Luminosite : %d\n", brightnessLevels[brightnessIndex]);
    changed = true;
  }

  if (wasPressed(BTN_DEMO)) {
    demoMode = !demoMode;
    Serial.printf("Mode demo : %s\n", demoMode ? "ON" : "OFF");
    changed = true;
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