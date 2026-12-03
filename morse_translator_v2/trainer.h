// ============================================================
//  trainer.h - modul 2: ANTRENAMENT pe 5 niveluri
//    1 Usor    : E T A I M N
//    2 Mediu   : literele cu 3 si 4 simboluri (S O K R D U G W B C F H J L P Q V X Y Z)
//    3 Alfabet : toate literele
//    4 Cifre   : cifrele 0-9
//    5 Cuvinte : cuvinte scurte (SOS, MEGA, MORSE...)
//  Nivel nou automat dupa LEVEL_UP_STREAK raspunsuri corecte la rand.
//  BACK = sari peste, CLEAR = schimba nivelul manual
// ============================================================
#pragma once
#include <Arduino.h>

void trainerEnter();          // la intrarea in mod
void trainerLeave();          // la iesire (afiseaza statisticile)
void trainerLetter(char c);
void trainerBack();
void trainerClear();
void trainerDraw();
