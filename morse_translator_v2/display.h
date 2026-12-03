// ============================================================
//  display.h - afisarea pe LCD-ul 16x2
//  Restul programului nu stie ce tip de LCD folosim: apeleaza
//  doar functiile de mai jos.
// ============================================================
#pragma once
#include <Arduino.h>

const char HEART_CHAR = 1;      // caracter custom: inimioara (vieti)

extern bool needRedraw;         // true = ecranul trebuie redesenat

void displayInit();
void displayClear();
void printLine(int row, const String& s);           // scrie o linie intreaga (16 caractere)
String lr(const String& left, const String& right); // text stanga + text aliniat la dreapta
