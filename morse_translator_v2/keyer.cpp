// ============================================================
//  keyer.cpp - logica tastei Morse: punct / linie / pauze
//  Totul e bazat pe millis(), deci programul nu se blocheaza
//  cat timp asteptam apasari.
// ============================================================
#include "keyer.h"
#include "config.h"
#include "morse.h"
#include "sound.h"
#include "display.h"

static bool keyDown = false;
static unsigned long pressStart = 0;
static unsigned long releaseTime = 0;
static String currentCode = "";
static bool wordGapAdded = true;

void keyerUpdate(bool pressed) {
  unsigned long now = millis();

  if (pressed && !keyDown) {                        // tocmai s-a apasat
    keyDown = true;
    pressStart = now;
    morseToneOn();
  }
  else if (!pressed && keyDown) {                   // tocmai s-a eliberat
    keyDown = false;
    morseToneOff();
    unsigned long d = now - pressStart;
    currentCode += (d < 2 * UNIT_MS) ? '.' : '-';
    releaseTime = now;
    wordGapAdded = false;
    if (currentCode.length() > 6) {                 // nicio litera nu are peste 6 simboluri
      onLetter('?');
      currentCode = "";
    }
    needRedraw = true;
  }
  else if (!keyDown && currentCode.length() > 0 && now - releaseTime > LETTER_GAP_MS) {
    onLetter(decodeMorse(currentCode));             // pauza de litera
    currentCode = "";
  }
  else if (!keyDown && !wordGapAdded && currentCode.length() == 0 &&
           now - releaseTime > WORD_GAP_MS) {
    onWordGap();                                    // pauza de cuvant
    wordGapAdded = true;
  }
}

void keyerReset() {
  morseToneOff();
  keyDown = false;
  currentCode = "";
  wordGapAdded = true;
}

bool keyerIsDown()         { return keyDown; }
const String& keyerCode()  { return currentCode; }

unsigned long keyerUnitMs() { return UNIT_MS; }
