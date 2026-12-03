// ============================================================
//  morse.h - tabela Morse: codare si decodare
// ============================================================
#pragma once
#include <Arduino.h>

const int NUM_SYMBOLS = 36;              // A-Z + 0-9

char decodeMorse(const String& code);    // ".-" -> 'A'; cod necunoscut -> '?'
const char* encodeChar(char c);          // 'A' -> ".-"; caracter necunoscut -> nullptr
const char* codeOf(char c);              // ca encodeChar, dar intoarce "?" in loc de nullptr
int  charIndex(char c);                  // A-Z -> 0..25, 0-9 -> 26..35, altfel -1
char indexChar(int i);                   // invers fata de charIndex
