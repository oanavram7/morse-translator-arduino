// ============================================================
//  trainer.cpp - modul 2: ANTRENAMENT pe 5 niveluri
// ============================================================
#include "trainer.h"
#include "config.h"
#include "display.h"
#include "keyer.h"
#include "morse.h"
#include "sound.h"
#include "stats.h"

static const int NUM_LEVELS = 5;
static const char* LEVEL_CHARS[4] = {
  "ETAIMN",                                   // 1 Usor
  "SOKRDUGWBCFHJLPQVXYZ",                     // 2 Mediu: literele cu 3 si 4 simboluri
  "ABCDEFGHIJKLMNOPQRSTUVWXYZ",               // 3 Alfabet
  "0123456789"                                // 4 Cifre
};
static const char* LEVEL_NAMES[NUM_LEVELS] = { "Usor", "Mediu", "Alfabet", "Cifre", "Cuvinte" };
static const char* WORDS[] = {                // 5 Cuvinte
  "SOS", "PMP", "LCD", "COD", "PIN", "LAB", "DA", "NU", "SUN", "CAT",
  "MEGA", "TEST", "CLUJ", "UTCN", "BIT", "CODE", "HELLO", "RADIO", "MORSE", "ALARM"
};
static const int NUM_WORDS = sizeof(WORDS) / sizeof(WORDS[0]);

static int level = 1;
static int score = 0, attempts = 0, streak = 0;
static String targetStr = "";         // litera sau cuvantul cerut
static int targetPos = 0;             // litera curenta din cuvant
static unsigned long targetShownAt = 0;

static void newTarget() {
  String prev = targetStr;
  for (int tries = 0; tries < 5; tries++) {          // evita aceeasi tinta de 2 ori
    if (level <= 4) {
      const char* set = LEVEL_CHARS[level - 1];
      targetStr = String(set[random(strlen(set))]);
    } else {
      targetStr = WORDS[random(NUM_WORDS)];
    }
    if (targetStr != prev) break;
  }
  targetPos = 0;
  targetShownAt = millis();
  needRedraw = true;
}

static void showLevel(bool levelUp) {
  displayClear();
  printLine(0, levelUp ? "  NIVEL NOU! :)" : "  Antrenament");
  printLine(1, "Nivel " + String(level) + ": " + LEVEL_NAMES[level - 1]);
  if (levelUp) melodyUp();
  delay(levelUp ? 900 : 1000);
  Serial.print(F("*** Nivel "));
  Serial.print(level);
  Serial.print(F(": "));
  Serial.print(LEVEL_NAMES[level - 1]);
  Serial.println(F(" ***"));
  needRedraw = true;
}

void trainerEnter() {
  showLevel(false);
  newTarget();
}

void trainerLeave() {
  if (attempts > 0) statsPrint();
}

void trainerLetter(char c) {
  char expected = targetStr[targetPos];
  unsigned long dt = millis() - targetShownAt;
  bool ok = (c == expected);
  statsRecord(expected, ok, dt);
  attempts++;
  logAnswer("[N" + String(level) + "]", expected, c, keyerCode(), ok, dt);

  if (ok) {
    score++;
    streak++;
    targetPos++;
    if (targetPos >= (int)targetStr.length()) {       // litera / cuvant terminat
      if (targetStr.length() > 1) { printLine(1, "Cuvant corect!"); melodyWord(); }
      else                        { printLine(1, "Corect! :)");     beepGood();   }
      if (streak >= LEVEL_UP_STREAK && level < NUM_LEVELS) {
        level++;
        streak = 0;
        showLevel(true);
      }
      newTarget();
    } else {                                          // urmatoarea litera din cuvant
      beepTick();
      targetShownAt = millis();
    }
  } else {
    streak = 0;
    printLine(1, String(expected) + "=" + codeOf(expected) + " (tu:" + String(c) + ")");
    beepBad();
    delay(900);
    targetShownAt = millis();                         // reincearca aceeasi litera
  }
  needRedraw = true;
}

void trainerBack() {
  Serial.print(F("[N")); Serial.print(level);
  Serial.print(F("] Sarit peste: ")); Serial.println(targetStr);
  keyerReset();
  streak = 0;
  newTarget();
}

void trainerClear() {
  level = level % NUM_LEVELS + 1;                     // 1 -> 2 -> ... -> 5 -> 1
  streak = 0;
  keyerReset();
  showLevel(false);
  newTarget();
}

void trainerDraw() {
  // ex: "N2 K        7/9"   /   "CA_ >-.-.     x4"
  printLine(0, lr("N" + String(level) + " " + targetStr,
                  String(score) + "/" + String(attempts)));
  String left = "";
  if (targetStr.length() > 1) left = targetStr.substring(0, targetPos) + "_ ";
  printLine(1, lr(left + ">" + keyerCode(), "x" + String(streak)));
}
