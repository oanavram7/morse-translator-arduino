// ============================================================
//  serial_mode.cpp - modul 4: SERIAL -> MORSE
// ============================================================
#include "serial_mode.h"
#include "buttons.h"
#include "display.h"
#include "keyer.h"
#include "morse.h"
#include "sound.h"
#include "stats.h"

static String serialShown = "";       // ultimele 16 caractere redate

static void playSymbol(char s) {
  unsigned long u = keyerUnitMs();
  morseToneOn();
  delay(s == '.' ? u : 3 * u);        // punct = 1 unitate, linie = 3
  morseToneOff();
  delay(u);                           // pauza intre simboluri = 1 unitate
}

static void playChar(char c) {
  unsigned long u = keyerUnitMs();
  if (c == ' ') {                     // pauza de cuvant: 7 unitati in total
    serialShown += ' ';
    delay(4 * u);
    return;
  }
  const char* code = encodeChar(c);
  if (!code) return;                  // caracter necunoscut -> ignorat
  if (c >= 'a' && c <= 'z') c -= 32;

  serialShown += c;
  if (serialShown.length() > 16) serialShown = serialShown.substring(serialShown.length() - 16);
  printLine(0, String(c) + " " + code);
  printLine(1, serialShown);
  Serial.print(c); Serial.print(' '); Serial.println(code);

  for (int i = 0; code[i]; i++) playSymbol(code[i]);
  delay(2 * u);                       // pauza de litera: 3 unitati in total
}

void serialModeEnter() {
  Serial.println(F("Scrie text in Serial Monitor si apasa Enter."));
  needRedraw = true;
}

void serialModeUpdate() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') continue;
    playChar(c);
    if (anyButtonPressed()) break;    // orice buton opreste redarea
  }
}

void serialModeClear() {
  serialShown = "";
  needRedraw = true;
}

void serialModeDraw() {
  printLine(0, "Serial->Morse");
  printLine(1, serialShown);
}

void serialCommands() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 's' || c == 'S') statsPrint();
    else if (c == 'r' || c == 'R') { statsReset(); Serial.println(F("Statistici sterse.")); }
  }
}
