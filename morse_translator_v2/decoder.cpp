// ============================================================
//  decoder.cpp - modul 1: DECODOR
// ============================================================
#include "decoder.h"
#include "display.h"
#include "keyer.h"

static String decodedText = "";       // ultimele 16 caractere decodate

static void addChar(char c) {
  decodedText += c;
  if (decodedText.length() > 16) decodedText = decodedText.substring(decodedText.length() - 16);
}

void decoderLetter(char c) {
  addChar(c);
  Serial.print(c);
  needRedraw = true;
}

void decoderWordGap() {
  addChar(' ');
  Serial.print(' ');
  needRedraw = true;
}

void decoderBack() {
  if (keyerCode().length() > 0) keyerReset();          // anuleaza litera in curs
  else if (decodedText.length() > 0) decodedText.remove(decodedText.length() - 1);
  needRedraw = true;
}

void decoderClear() {
  decodedText = "";
  keyerReset();
  needRedraw = true;
}

void decoderDraw() {
  // ex: ">.-             "  /  "SOS AB          "
  printLine(0, ">" + keyerCode());
  printLine(1, decodedText);
}
