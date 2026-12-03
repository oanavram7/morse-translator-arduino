// ============================================================
//  buttons.h - cele 4 butoane, cu debounce
// ============================================================
#pragma once
#include <Arduino.h>

struct Button {
  int pin;
  bool stable;              // true = apasat (dupa debounce)
  bool lastRaw;
  unsigned long lastChange;
};

extern Button btnKey, btnMode, btnBack, btnClear;

void buttonsInit();
bool updateButton(Button& b);   // intoarce true DOAR in momentul apasarii
bool anyButtonPressed();        // citire directa, fara debounce
