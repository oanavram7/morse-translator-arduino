// ============================================================
//  challenge.cpp - modul 3: PROVOCARE (60 s, 3 vieti)
// ============================================================
#include "challenge.h"
#include "config.h"
#include "display.h"
#include "keyer.h"
#include "morse.h"
#include "sound.h"
#include "stats.h"

enum GameState { GAME_READY, GAME_PLAYING, GAME_OVER };

static const char* LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

static GameState game = GAME_READY;
static unsigned long gameStart = 0;
static int lives = START_LIVES;
static int gameScore = 0, gameAttempts = 0, highScore = 0;
static unsigned long gameTimeSum = 0;
static int lastSecShown = -1;
static char target = 'A';
static unsigned long targetShownAt = 0;

static void newTarget() {
  char prev = target;
  do {
    target = LETTERS[random(strlen(LETTERS))];
  } while (target == prev);
  targetShownAt = millis();
  needRedraw = true;
}

static void startGame() {
  keyerReset();
  displayClear();
  for (int i = 3; i >= 1; i--) {                  // numaratoare inversa
    printLine(0, "  Pregatit(a)?");
    printLine(1, "       " + String(i));
    beepCountdown(false);
    delay(800);
  }
  printLine(1, "     START!");
  beepCountdown(true);
  delay(400);

  game = GAME_PLAYING;
  lives = START_LIVES;
  gameScore = 0;
  gameAttempts = 0;
  gameTimeSum = 0;
  lastSecShown = -1;
  gameStart = millis();
  newTarget();
  Serial.println();
  Serial.println(F("=== PROVOCARE: 60 de secunde, 3 vieti ==="));
}

static void gameOver(bool timeUp) {
  game = GAME_OVER;
  keyerReset();
  bool record = gameScore > highScore;
  if (record) highScore = gameScore;

  displayClear();
  printLine(0, timeUp ? "TIMP EXPIRAT!" : "GAME OVER!");
  printLine(1, record ? "RECORD NOU! " + String(gameScore) : "Puncte: " + String(gameScore));
  if (record) melodyUp(); else melodyDown();

  Serial.println();
  Serial.println(F("========= PROVOCARE TERMINATA ========="));
  Serial.print(timeUp ? F("Motiv: timp expirat") : F("Motiv: fara vieti"));
  Serial.print(F(" | Puncte: "));  Serial.print(gameScore);
  Serial.print(F(" | Record: "));  Serial.println(highScore);
  Serial.print(F("Incercari: "));  Serial.print(gameAttempts);
  if (gameAttempts > 0) {
    Serial.print(F(" | Precizie: "));
    Serial.print(percent(gameScore, gameAttempts));
    Serial.print(F("% | Timp mediu: "));
    printSeconds(gameTimeSum / gameAttempts);
  }
  Serial.println();
  statsPrint();

  delay(2000);
  needRedraw = true;
}

void challengeEnter()     { game = GAME_READY; needRedraw = true; }
void challengeLeave()     { game = GAME_READY; }
bool challengeIsPlaying() { return game == GAME_PLAYING; }

void challengeLetter(char c) {
  if (game != GAME_PLAYING) return;
  unsigned long dt = millis() - targetShownAt;
  bool ok = (c == target);
  statsRecord(target, ok, dt);
  gameAttempts++;
  gameTimeSum += dt;
  logAnswer("[PR]", target, c, keyerCode(), ok, dt);

  if (ok) {
    gameScore++;
    beepGood();
  } else {
    lives--;
    printLine(1, String(target) + "=" + codeOf(target) + " (tu:" + String(c) + ")");
    beepBad();
    if (lives <= 0) { gameOver(false); return; }
    delay(600);
  }
  newTarget();
}

void challengeUpdate() {
  if (game != GAME_PLAYING) return;
  unsigned long elapsed = millis() - gameStart;
  if (elapsed >= CHALLENGE_MS) { gameOver(true); return; }
  int sec = (CHALLENGE_MS - elapsed + 999) / 1000;
  if (sec != lastSecShown) {
    lastSecShown = sec;
    needRedraw = true;
    if (sec <= 5 && !keyerIsDown()) tickTock();     // tic-tac la final
  }
}

void challengeBack() {
  if (game == GAME_PLAYING) {
    keyerReset();
    game = GAME_READY;
    Serial.println(F("Provocare oprita."));
    needRedraw = true;
  }
}

void challengeClear() {
  if (game != GAME_PLAYING) startGame();
}

void challengeDraw() {
  if (game == GAME_READY) {
    printLine(0, "PROVOCARE 60s");
    printLine(1, lr("CLEAR=start", "R:" + String(highScore)));
  } else if (game == GAME_PLAYING) {
    // ex: "T:45 Lit:K   ** "  /  ">-.-        P:12"   (* = inimioara)
    String hearts = "";
    for (int i = 0; i < START_LIVES; i++) hearts += (i < lives) ? HEART_CHAR : ' ';
    printLine(0, lr("T:" + String(lastSecShown) + " Lit:" + String(target), hearts));
    printLine(1, lr(">" + keyerCode(), "P:" + String(gameScore)));
  } else {
    printLine(0, "Pct:" + String(gameScore) + " Rec:" + String(highScore));
    printLine(1, "CLEAR = joc nou");
  }
}
