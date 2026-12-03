// ============================================================
//  keyer.h - logica tastei Morse: punct / linie / pauze
//
//  Reguli de timp (setate in config.h; 1 unitate = UNIT_MS = durata unui punct):
//    apasare < 2 unitati     -> punct, altfel linie
//    pauza > LETTER_GAP_MS   -> litera terminata  (onLetter)
//    pauza > WORD_GAP_MS     -> cuvant terminat   (onWordGap)
//  Standardul Morse cere 7 unitati pentru spatiu; aici e mai lung (2 s),
//  ca sa nu apara spatii nedorite cand tastezi mai incet.
// ============================================================
#pragma once
#include <Arduino.h>

void keyerUpdate(bool pressed);   // de apelat in fiecare loop()
void keyerReset();                // uita litera in curs si opreste tonul
bool keyerIsDown();
const String& keyerCode();        // punctele/liniile literei in curs (ex: ".-")

unsigned long keyerUnitMs();      // durata unui punct (UNIT_MS din config.h)

// Implementate in fisierul principal (.ino), care stie modul curent:
void onLetter(char c);
void onWordGap();
