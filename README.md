# Morse Code Translator & Trainer

An Arduino device that turns button presses into Morse code and text. It decodes what you key in, teaches you the Morse alphabet in five levels, runs a 60-second challenge game and plays text typed on a computer as Morse sound.

Course project for **Microprocessor Design** (Technical University of Cluj-Napoca, 2026).

## Features

The **MODE** button cycles through four modes:

| Mode | What it does |
|---|---|
| **1. Decoder** | Key Morse on the KEY button; the decoded text appears on the LCD. |
| **2. Trainer** | The LCD shows a target letter, digit or word and you key it in. Five levels; 10 correct answers in a row unlock the next one. |
| **3. Challenge** | 60 seconds and 3 lives to key as many random letters as possible, with a high score. |
| **4. Serial → Morse** | Text typed in the Serial Monitor is shown on the LCD and played on the buzzer. |

Trainer levels are ordered by code length:

| Level | Characters |
|---|---|
| 1 Easy | E T A I M N (1–2 symbols) |
| 2 Medium | letters with 3–4 symbols |
| 3 Alphabet | all 26 letters |
| 4 Digits | 0–9 (5 symbols each) |
| 5 Words | short words such as SOS, CODE, MORSE |

In modes 1–3 the Serial Monitor also logs every answer, and two commands are available: `s` prints per-letter statistics (accuracy, average response time, hardest letters) and `r` resets them.

## How it works

Timing is measured with `millis()`, so the program never blocks while waiting for input. One Morse unit is 150 ms (8 words per minute):

- a press shorter than 2 units is a **dot**, a longer one is a **dash**;
- a pause longer than 3 units ends the **letter**;
- a pause longer than 2 seconds ends the **word** and inserts a space.

All timing and pin settings live in `config.h`.

## Hardware

- Arduino Mega 2560
- 16×2 LCD with I2C module
- 4 push-buttons (KEY, MODE, BACK, CLEAR)
- passive buzzer (KY-006)
- breadboard and jumper wires

### Wiring

| Component | Arduino Mega pin |
|---|---|
| LCD SDA / SCL | 20 / 21 |
| LCD VCC / GND | 5V / GND |
| KEY button | D2 |
| Buzzer (S) | D3 |
| MODE button | D4 |
| BACK button | D5 |
| CLEAR button | D6 |

Each button connects its pin to GND; the internal pull-up resistors are used, so no external resistors are needed.

## Code structure

The sketch is split into modules, each shown as a tab in the Arduino IDE:

| File | Responsibility |
|---|---|
| `morse_translator_v2.ino` | `setup()`, `loop()` and mode switching |
| `config.h` | pins, timing and game settings |
| `keyer.*` | dot/dash and letter/word detection |
| `morse.*` | Morse table, encoding and decoding |
| `buttons.*` | debounced buttons |
| `display.*` | LCD output |
| `sound.*` | buzzer tones and melodies |
| `decoder.*`, `trainer.*`, `challenge.*`, `serial_mode.*` | the four modes |
| `stats.*` | statistics on the Serial Monitor |

## Running it

1. Install the **LiquidCrystal I2C** library (Frank de Brabander) from the Arduino IDE Library Manager.
2. Open `morse_translator_v2/morse_translator_v2.ino`.
3. Select **Tools → Board → Arduino Mega or Mega 2560** and the right port.
4. Upload, then open the Serial Monitor at **9600 baud**.

If the LCD stays blank, change `LCD_I2C_ADDR` in `config.h` from `0x27` to `0x3F`.
