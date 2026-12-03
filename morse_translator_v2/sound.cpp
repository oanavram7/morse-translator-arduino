// ============================================================
//  sound.cpp - toate sunetele buzzer-ului (buzzer pasiv + tone())
// ============================================================
#include "sound.h"
#include "config.h"

void soundInit()    { pinMode(BUZZER_PIN, OUTPUT); }
void morseToneOn()  { tone(BUZZER_PIN, TONE_HZ); }
void morseToneOff() { noTone(BUZZER_PIN); }

void beepStartup()  { tone(BUZZER_PIN, 1000, 150); }

void beepGood() {
  tone(BUZZER_PIN, 1200, 80);  delay(110);
  tone(BUZZER_PIN, 1600, 120); delay(150);
}

void beepBad()  { tone(BUZZER_PIN, 250, 350); delay(400); }
void beepTick() { tone(BUZZER_PIN, 1500, 40); delay(50); }

void beepCountdown(bool go) {
  if (go) tone(BUZZER_PIN, 1760, 300);
  else    tone(BUZZER_PIN, 880, 150);
}

void tickTock() { tone(BUZZER_PIN, 2000, 15); }

void melodyUp() {
  int notes[] = { 523, 659, 784, 1047 };          // Do Mi Sol Do
  for (int i = 0; i < 4; i++) { tone(BUZZER_PIN, notes[i], 120); delay(140); }
}

void melodyDown() {
  int notes[] = { 784, 659, 523, 392 };
  for (int i = 0; i < 4; i++) { tone(BUZZER_PIN, notes[i], 160); delay(190); }
}

void melodyWord() {
  tone(BUZZER_PIN, 1047, 80);  delay(100);
  tone(BUZZER_PIN, 1319, 80);  delay(100);
  tone(BUZZER_PIN, 1568, 150); delay(170);
}
