// ============================================================
//  config.h - toate setarile proiectului intr-un singur loc
//  (pini, tipul de LCD, viteze, durata provocarii etc.)
// ============================================================
#pragma once
#include <Arduino.h>

// ---------------- LCD ----------------
#define LCD_I2C      1      // 1 = LCD 16x2 cu modul I2C, 0 = LCD paralel simplu
#define LCD_I2C_ADDR 0x27   // daca ecranul ramane gol, incearca 0x3F

// ---------------- Pini (Arduino Mega) ----------------
// LCD I2C: SDA -> pin 20, SCL -> pin 21 (fixati de placa, nu se seteaza aici)
const int PIN_KEY    = 2;   // tasta Morse
const int BUZZER_PIN = 3;   // buzzer pasiv KY-006 (S)
const int PIN_MODE   = 4;   // schimba modul
const int PIN_BACK   = 5;   // inapoi / sari peste / opreste jocul
const int PIN_CLEAR  = 6;   // sterge / schimba nivelul / start joc

// ---------------- Viteza Morse ----------------
// 1 unitate = durata unui punct. Viteza in WPM = 1200 / UNIT_MS -> 150 ms = 8 WPM
const unsigned long UNIT_MS = 150;
const unsigned long LETTER_GAP_MS = 3 * UNIT_MS;  // pauza dupa care se termina litera (0,45 s)
const unsigned long WORD_GAP_MS   = 2000;         // pauza dupa care se pune spatiu (2 s)
const int TONE_HZ = 700;                      // frecventa tonului Morse

// ---------------- Antrenament / provocare ----------------
const unsigned long CHALLENGE_MS = 60000UL;   // durata provocarii (60 s)
const int START_LIVES     = 3;                // vieti in provocare
const int LEVEL_UP_STREAK = 10;               // corecte la rand pentru nivel nou
