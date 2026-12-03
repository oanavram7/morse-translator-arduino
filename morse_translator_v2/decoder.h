// ============================================================
//  decoder.h - modul 1: DECODOR
//  Tastezi Morse, textul decodat apare pe LCD si pe Serial.
//  BACK = sterge ultimul caracter, CLEAR = sterge tot
// ============================================================
#pragma once
#include <Arduino.h>

void decoderLetter(char c);
void decoderWordGap();
void decoderBack();
void decoderClear();
void decoderDraw();
