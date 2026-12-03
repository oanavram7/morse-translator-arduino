// ============================================================
//  buttons.cpp - cele 4 butoane, cu debounce
//  Butoanele sunt legate intre pin si GND; folosim rezistenta
//  de pull-up interna, deci apasat = LOW.
// ============================================================
#include "buttons.h"
#include "config.h"

const unsigned long DEBOUNCE_MS = 15;

Button btnKey   = { PIN_KEY,   false, false, 0 };
Button btnMode  = { PIN_MODE,  false, false, 0 };
Button btnBack  = { PIN_BACK,  false, false, 0 };
Button btnClear = { PIN_CLEAR, false, false, 0 };

void buttonsInit() {
  pinMode(PIN_KEY,   INPUT_PULLUP);
  pinMode(PIN_MODE,  INPUT_PULLUP);
  pinMode(PIN_BACK,  INPUT_PULLUP);
  pinMode(PIN_CLEAR, INPUT_PULLUP);
}

bool updateButton(Button& b) {
  bool raw = (digitalRead(b.pin) == LOW);
  unsigned long now = millis();
  if (raw != b.lastRaw) { b.lastRaw = raw; b.lastChange = now; }
  if (now - b.lastChange > DEBOUNCE_MS && raw != b.stable) {
    b.stable = raw;
    return raw;                     // true doar pe frontul de apasare
  }
  return false;
}

bool anyButtonPressed() {
  return digitalRead(PIN_MODE) == LOW || digitalRead(PIN_BACK) == LOW ||
         digitalRead(PIN_CLEAR) == LOW || digitalRead(PIN_KEY) == LOW;
}
