// ============================================================
//  stats.cpp - statistici pe Serial Monitor
// ============================================================
#include "stats.h"
#include "morse.h"

static unsigned int  statAttempts[NUM_SYMBOLS];
static unsigned int  statCorrect[NUM_SYMBOLS];
static unsigned long statTimeMs[NUM_SYMBOLS];     // suma timpilor de raspuns

void statsReset() {
  for (int i = 0; i < NUM_SYMBOLS; i++) {
    statAttempts[i] = 0;
    statCorrect[i] = 0;
    statTimeMs[i] = 0;
  }
}

void statsRecord(char expected, bool ok, unsigned long dt) {
  int i = charIndex(expected);
  if (i < 0) return;
  statAttempts[i]++;
  if (ok) statCorrect[i]++;
  statTimeMs[i] += dt;
}

void printSeconds(unsigned long ms) {
  Serial.print(ms / 1000);
  Serial.print('.');
  unsigned long cs = (ms % 1000) / 10;
  if (cs < 10) Serial.print('0');
  Serial.print(cs);
  Serial.print('s');
}

unsigned long percent(unsigned long part, unsigned long total) {
  return total ? part * 100UL / total : 0;
}

static void printPadded(unsigned long v, int width) {
  String s = String(v);
  for (int i = s.length(); i < width; i++) Serial.print(' ');
  Serial.print(s);
}

void statsPrint() {
  unsigned long totA = 0, totC = 0, totT = 0;
  for (int i = 0; i < NUM_SYMBOLS; i++) {
    totA += statAttempts[i];
    totC += statCorrect[i];
    totT += statTimeMs[i];
  }

  Serial.println();
  Serial.println(F("=============== STATISTICI ==============="));
  if (totA == 0) {
    Serial.println(F("Nicio incercare inca. Intra in ANTRENAMENT sau PROVOCARE."));
    return;
  }
  Serial.print(F("Total: "));         Serial.print(totA);
  Serial.print(F(" incercari, "));    Serial.print(totC);
  Serial.print(F(" corecte ("));      Serial.print(percent(totC, totA));
  Serial.print(F("%), timp mediu ")); printSeconds(totT / totA);
  Serial.println();
  Serial.println();
  Serial.println(F("Simbol  Cod     Incercari  Corecte    %   Timp mediu"));

  for (int i = 0; i < NUM_SYMBOLS; i++) {
    if (statAttempts[i] == 0) continue;
    char c = indexChar(i);
    String code = codeOf(c);
    Serial.print(F("  "));
    Serial.print(c);
    Serial.print(F("     "));
    Serial.print(code);
    for (int k = code.length(); k < 6; k++) Serial.print(' ');
    printPadded(statAttempts[i], 10);
    printPadded(statCorrect[i], 9);
    printPadded(percent(statCorrect[i], statAttempts[i]), 6);
    Serial.print(F("   "));
    printSeconds(statTimeMs[i] / statAttempts[i]);
    Serial.println();
  }

  // cele mai grele 3 simboluri (minim 2 incercari, sub 100%)
  Serial.println();
  Serial.print(F("Cele mai grele: "));
  bool used[NUM_SYMBOLS];
  for (int i = 0; i < NUM_SYMBOLS; i++) used[i] = false;
  int found = 0;
  for (int k = 0; k < 3; k++) {
    int best = -1;
    unsigned long bestPct = 101;
    for (int i = 0; i < NUM_SYMBOLS; i++) {
      if (used[i] || statAttempts[i] < 2) continue;
      unsigned long p = percent(statCorrect[i], statAttempts[i]);
      if (p < bestPct) { bestPct = p; best = i; }
    }
    if (best < 0 || bestPct >= 100) break;
    used[best] = true;
    if (found) Serial.print(F(", "));
    Serial.print(indexChar(best));
    Serial.print(F(" ("));
    Serial.print(codeOf(indexChar(best)));
    Serial.print(F(") "));
    Serial.print(bestPct);
    Serial.print('%');
    found++;
  }
  if (!found) Serial.print(F("niciuna (minim 2 incercari pe litera)"));
  Serial.println();
  Serial.println(F("=========================================="));
}

void logAnswer(const String& tag, char expected, char got,
               const String& typed, bool ok, unsigned long dt) {
  Serial.print(tag);
  Serial.print(F(" Tinta: "));
  Serial.print(expected);
  Serial.print(' ');
  Serial.print(codeOf(expected));
  Serial.print(F("  | Tu: "));
  Serial.print(got);
  Serial.print(' ');
  Serial.print(typed);
  Serial.print(ok ? F("  | CORECT | ") : F("  | GRESIT | "));
  printSeconds(dt);
  Serial.println();
}
