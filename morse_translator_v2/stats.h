// ============================================================
//  stats.h - statistici pe Serial Monitor
//  (procent de reusita si timp mediu de raspuns pe fiecare litera)
// ============================================================
#pragma once
#include <Arduino.h>

void statsReset();
void statsRecord(char expected, bool ok, unsigned long dt);
void statsPrint();     // tabelul complet + cele mai grele 3 litere

// o linie pe Serial pentru fiecare raspuns
void logAnswer(const String& tag, char expected, char got,
               const String& typed, bool ok, unsigned long dt);

void printSeconds(unsigned long ms);                        // ex: 1.62s
unsigned long percent(unsigned long part, unsigned long total);
