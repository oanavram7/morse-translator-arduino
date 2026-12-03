// ============================================================
//  morse.cpp - tabela Morse: codare si decodare
// ============================================================
#include "morse.h"

static const char* MORSE_LETTERS[26] = {
  ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",   // A-I
  ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.",  // J-R
  "...",  "-",    "..-",  "...-", ".--",  "-..-", "-.--", "--.."          // S-Z
};

static const char* MORSE_DIGITS[10] = {
  "-----", ".----", "..---", "...--", "....-",
  ".....", "-....", "--...", "---..", "----."
};

char decodeMorse(const String& code) {
  for (int i = 0; i < 26; i++) if (code == MORSE_LETTERS[i]) return 'A' + i;
  for (int i = 0; i < 10; i++) if (code == MORSE_DIGITS[i])  return '0' + i;
  return '?';
}

const char* encodeChar(char c) {
  if (c >= 'a' && c <= 'z') c -= 32;               // litere mici -> mari
  if (c >= 'A' && c <= 'Z') return MORSE_LETTERS[c - 'A'];
  if (c >= '0' && c <= '9') return MORSE_DIGITS[c - '0'];
  return nullptr;
}

const char* codeOf(char c) {
  const char* k = encodeChar(c);
  return k ? k : "?";
}

int charIndex(char c) {
  if (c >= 'A' && c <= 'Z') return c - 'A';
  if (c >= '0' && c <= '9') return 26 + (c - '0');
  return -1;
}

char indexChar(int i) {
  return i < 26 ? (char)('A' + i) : (char)('0' + (i - 26));
}
