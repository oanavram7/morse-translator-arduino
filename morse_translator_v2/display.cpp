// ============================================================
//  display.cpp - afisarea pe LCD-ul 16x2 (I2C sau paralel)
// ============================================================
#include "display.h"
#include "config.h"

#if LCD_I2C
  #include <Wire.h>
  #include <LiquidCrystal_I2C.h>   // librarie: "LiquidCrystal I2C" (Frank de Brabander)
  static LiquidCrystal_I2C lcd(LCD_I2C_ADDR, 16, 2);
#else
  #include <LiquidCrystal.h>
  // RS, E, D4, D5, D6, D7
  static LiquidCrystal lcd(12, 11, 10, 9, 8, 7);
#endif

bool needRedraw = true;

static byte HEART[8] = {
  0b00000, 0b01010, 0b11111, 0b11111, 0b11111, 0b01110, 0b00100, 0b00000
};

void displayInit() {
#if LCD_I2C
  lcd.init();
  lcd.backlight();
#else
  lcd.begin(16, 2);
#endif
  lcd.createChar(HEART_CHAR, HEART);
}

void displayClear() {
  lcd.clear();
}

static String pad16(String s) {
  while (s.length() < 16) s += ' ';
  return s.substring(0, 16);
}

void printLine(int row, const String& s) {
  lcd.setCursor(0, row);
  lcd.print(pad16(s));          // completam cu spatii ca sa stergem textul vechi
}

String lr(const String& left, const String& right) {
  String s = left;
  while (s.length() + right.length() < 16) s += ' ';
  return s + right;
}
