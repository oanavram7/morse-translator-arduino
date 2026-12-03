// ============================================================
//  challenge.h - modul 3: PROVOCARE
//  Cat mai multe litere corecte in 60 de secunde, cu 3 vieti.
//  CLEAR = start joc, BACK = opreste jocul
// ============================================================
#pragma once
#include <Arduino.h>

void challengeEnter();
void challengeLeave();
bool challengeIsPlaying();
void challengeLetter(char c);
void challengeUpdate();       // cronometrul; de apelat in fiecare loop()
void challengeBack();
void challengeClear();
void challengeDraw();
