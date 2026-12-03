/*
 * ============================================================
 *  TRADUCATOR COD MORSE v2 - Arduino Mega + LCD 16x2 I2C + butoane
 *  Proiect PMP
 * ============================================================
 *
 *  STRUCTURA PROIECTULUI (fiecare fisier apare ca tab in Arduino IDE)
 *
 *    morse_translator_v2.ino  - fisierul principal: setup(), loop(),
 *                               schimbarea modurilor
 *    config.h                 - pini si setari (viteza, durata jocului...)
 *    morse.h / .cpp           - tabela Morse: codare si decodare
 *    buttons.h / .cpp         - cele 4 butoane, cu debounce
 *    display.h / .cpp         - afisarea pe LCD
 *    sound.h / .cpp           - sunetele buzzer-ului
 *    keyer.h / .cpp           - tasta Morse: punct / linie / pauze
 *    stats.h / .cpp           - statistici pe Serial Monitor
 *    decoder.h / .cpp         - modul 1: DECODOR
 *    trainer.h / .cpp         - modul 2: ANTRENAMENT (5 niveluri)
 *    challenge.h / .cpp       - modul 3: PROVOCARE (60 s, 3 vieti)
 *    serial_mode.h / .cpp     - modul 4: SERIAL -> MORSE
 *
 *  ---------------- CONEXIUNI (Arduino Mega) ----------------
 *  LCD I2C:  VCC->5V, GND->GND, SDA->pin 20, SCL->pin 21
 *  Butoane (un picior la pin, celalalt la GND, fara rezistente):
 *    KEY -> D2   MODE -> D4   BACK -> D5   CLEAR -> D6
 *  Buzzer pasiv KY-006: S->D3, (-)->GND
 *  Viteza Morse e fixa: 8 cuvinte pe minut (UNIT_MS = 150 in config.h).
 *
 *  ---------------- MODURI (butonul MODE le schimba) ----------------
 *  1. DECODOR       KEY = Morse | BACK = sterge ultimul | CLEAR = sterge tot
 *  2. ANTRENAMENT   KEY = Morse | BACK = sari peste      | CLEAR = schimba nivelul
 *  3. PROVOCARE     CLEAR = start joc | BACK = opreste jocul | KEY = Morse
 *  4. SERIAL->MORSE scrii text in Serial Monitor, se reda pe buzzer
 *
 *  Comenzi in Serial Monitor (9600 baud), in modurile 1-3:
 *    s = afiseaza statisticile      r = sterge statisticile
 * ============================================================
 */

#include "config.h"
#include "buttons.h"
#include "display.h"
#include "sound.h"
#include "keyer.h"
#include "stats.h"
#include "decoder.h"
#include "trainer.h"
#include "challenge.h"
#include "serial_mode.h"

enum Mode { MODE_DECODE, MODE_TRAIN, MODE_CHALLENGE, MODE_SERIAL, MODE_COUNT };
Mode mode = MODE_DECODE;

// ---------------- Apelate de keyer cand se termina o litera / un cuvant ----------------
void onLetter(char c) {
  switch (mode) {
    case MODE_DECODE:    decoderLetter(c);   break;
    case MODE_TRAIN:     trainerLetter(c);   break;
    case MODE_CHALLENGE: challengeLetter(c); break;
    default: break;
  }
  needRedraw = true;
}

void onWordGap() {
  if (mode == MODE_DECODE) decoderWordGap();
}

// ---------------- Afisare ----------------
void drawScreen() {
  switch (mode) {
    case MODE_DECODE:    decoderDraw();    break;
    case MODE_TRAIN:     trainerDraw();    break;
    case MODE_CHALLENGE: challengeDraw();  break;
    case MODE_SERIAL:    serialModeDraw(); break;
    default: break;
  }
  needRedraw = false;
}

void showModeName() {
  const char* names[] = { "1. DECODOR", "2. ANTRENAMENT", "3. PROVOCARE 60s", "4. SERIAL->MORSE" };
  displayClear();
  printLine(0, "Mod:");
  printLine(1, names[mode]);
  delay(900);
  needRedraw = true;
}

// ---------------- Schimbarea modului ----------------
void changeMode() {
  // iesirea din modul vechi
  if (mode == MODE_TRAIN)     trainerLeave();
  if (mode == MODE_CHALLENGE) challengeLeave();
  keyerReset();

  mode = (Mode)((mode + 1) % MODE_COUNT);

  // intrarea in modul nou
  showModeName();
  if (mode == MODE_TRAIN)     trainerEnter();
  if (mode == MODE_CHALLENGE) challengeEnter();
  if (mode == MODE_SERIAL)    serialModeEnter();
}

// ---------------- Butoanele BACK si CLEAR depind de mod ----------------
void handleBack() {
  switch (mode) {
    case MODE_DECODE:    decoderBack();   break;
    case MODE_TRAIN:     trainerBack();   break;
    case MODE_CHALLENGE: challengeBack(); break;
    default: break;
  }
}

void handleClear() {
  switch (mode) {
    case MODE_DECODE:    decoderClear();    break;
    case MODE_TRAIN:     trainerClear();    break;
    case MODE_CHALLENGE: challengeClear();  break;
    case MODE_SERIAL:    serialModeClear(); break;
    default: break;
  }
}

// ============================================================
void setup() {
  buttonsInit();
  soundInit();
  Serial.begin(9600);
  displayInit();
  randomSeed(analogRead(A2));        // pin liber -> valoare aleatoare
  statsReset();

  printLine(0, "Traducator Morse");
  printLine(1, "v2  MODE=schimba");
  beepStartup();
  delay(1800);

  Serial.println(F("=== Traducator Morse v2 ==="));
  Serial.println(F("KEY = tasta Morse, MODE = schimba modul"));
  Serial.println(F("Comenzi: s = statistici, r = sterge statisticile"));
  showModeName();
}

void loop() {
  bool modePressed  = updateButton(btnMode);
  bool backPressed  = updateButton(btnBack);
  bool clearPressed = updateButton(btnClear);
  updateButton(btnKey);

  if (modePressed)  changeMode();
  if (backPressed)  handleBack();
  if (clearPressed) handleClear();

  if (mode == MODE_SERIAL) {
    serialModeUpdate();
  } else {
    serialCommands();
    if (mode == MODE_CHALLENGE && !challengeIsPlaying()) {
      if (keyerIsDown()) keyerReset();     // tasta ignorata in afara jocului
    } else {
      keyerUpdate(btnKey.stable);
    }
    if (mode == MODE_CHALLENGE) challengeUpdate();
  }

  if (needRedraw) drawScreen();
}
