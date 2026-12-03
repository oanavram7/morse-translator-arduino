// ============================================================
//  sound.h - toate sunetele buzzer-ului
// ============================================================
#pragma once
#include <Arduino.h>

void soundInit();
void morseToneOn();             // tonul cat timp e apasata tasta
void morseToneOff();
void beepStartup();
void beepGood();                // raspuns corect
void beepBad();                 // raspuns gresit
void beepTick();                // litera corecta in mijlocul unui cuvant
void beepCountdown(bool go);    // 3-2-1 (go = false) si START (go = true)
void tickTock();                // ultimele secunde din provocare
void melodyUp();                // nivel nou / record nou
void melodyDown();              // game over
void melodyWord();              // cuvant terminat
