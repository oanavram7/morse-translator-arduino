// ============================================================
//  serial_mode.h - modul 4: SERIAL -> MORSE
//  Textul scris in Serial Monitor (9600 baud) e redat in Morse
//  pe buzzer. CLEAR = sterge ecranul.
//  Tot aici: comenzile s / r (statistici) din celelalte moduri.
// ============================================================
#pragma once
#include <Arduino.h>

void serialModeEnter();
void serialModeUpdate();
void serialModeClear();
void serialModeDraw();
void serialCommands();    // s = statistici, r = sterge statisticile
