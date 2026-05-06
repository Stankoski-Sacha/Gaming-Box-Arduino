# 🎮 Arduino Gaming Box

A handheld mini gaming console built on an **Arduino Uno R3**, featuring **8 casino & skill-based minigames** displayed on dual 16×2 I²C LCD screens and controlled with a 4-button D-pad and a potentiometer.

---

## 📸 Circuit Preview

<img width="1420" height="681" alt="Capture d’écran du 2026-05-06 12-56-05" src="https://github.com/user-attachments/assets/98272e5d-5ec3-46d9-a29b-aad9e0aae502" />

To see a detailled model of the breadboard and circuits, go to board_design and look at the .pdf
---

## 🗂️ Table of Contents

- [Features](#features)
- [Hardware](#hardware)
  - [Bill of Materials](#bill-of-materials)
  - [Wiring](#wiring)
- [Software](#software)
  - [Dependencies](#dependencies)
  - [Project Structure](#project-structure)
  - [How to Flash](#how-to-flash)
- [Controls](#controls)
- [Games](#games)
  - [1. Slots](#1-slots)
  - [2. Coin Flip](#2-coin-flip)
  - [3. BlackJack](#3-blackjack)
  - [4. Higher or Lower](#4-higher-or-lower)
  - [5. Reaction Game](#5-reaction-game)
  - [6. Plinko](#6-plinko)
  - [7. Horse Betting](#7-horse-betting)
  - [8. Roulette](#8-roulette)
- [Architecture](#architecture)
- [Known Limitations & TODOs](#known-limitations--todos)

---

## ✨ Features

- 8 playable minigames in a single Arduino sketch
- Dual 16×2 I²C LCD screens — one for gameplay, one for info/stats
- D-pad navigation (UP / DOWN / LEFT / RIGHT) using internal pull-up resistors
- Potentiometer input for analog number selection
- Object-oriented design with a shared `Game` base class and a `GameManager`
- Hardware-seeded RNG via `randomSeed(analogRead(1))` for genuine randomness

---

## 🔧 Hardware

### Bill of Materials

| Ref | Qty | Component |
|-----|-----|-----------|
| U1 | 1 | Arduino Uno R3 |
| U2 | 1 | 16×2 I²C LCD (PCF8574, address `0x27`) — *Game screen* |
| U3 | 1 | 16×2 I²C LCD (PCF8574, address `0x26`) — *Info screen* |
| S1, S2, S3, S4 | 4 | Push-button (D-pad: UP, DOWN, LEFT, RIGHT) |
| — | 1 | Potentiometer (10 kΩ recommended) |

### Wiring

| Arduino Pin | Connected To |
|-------------|-------------|
| `D2` | LEFT button (INPUT_PULLUP) |
| `D3` | RIGHT button (INPUT_PULLUP) |
| `D4` | UP button (INPUT_PULLUP) |
| `D5` | DOWN button (INPUT_PULLUP) |
| `A0` | Potentiometer wiper |
| `SDA (A4)` | SDA on both LCDs |
| `SCL (A5)` | SCL on both LCDs |
| `5V` | VCC on both LCDs |
| `GND` | GND on both LCDs & buttons |

> Both LCDs share the same I²C bus. They are told apart by their I²C addresses (`0x27` and `0x26`). Make sure your second LCD module has its address solder-jumpers set to `0x26` (A0 bridged).

---

## 💻 Software

### Dependencies

| Library | Install via |
|---------|------------|
| `LiquidCrystal_I2C` | Arduino Library Manager → search *"LiquidCrystal I2C"* (Frank de Brabander) |
| `Wire` | Built-in (Arduino core) |

### Project Structure

```
arduino-gaming-box/
├── main.ino                          # Full sketch — all games in one file
├── bom.csv                           # Bill of Materials
├── MicroController_project_visualisation.pdf   # Tinkercad schematic
└── README.md
```

### How to Flash

1. Open `main.ino` in the [Arduino IDE](https://www.arduino.cc/en/software) (v1.8+ or v2+).
2. Install the `LiquidCrystal_I2C` library if not already present.
3. Select **Board:** `Arduino Uno` and the correct **Port**.
4. Click **Upload** (→).

---

## 🕹️ Controls

| Button | Pin | Action |
|--------|-----|--------|
| **UP** | D4 | Confirm / Play / Submit guess |
| **DOWN** | D5 | Quit current game / back to menu |
| **LEFT** | D2 | Navigate left in menu / Hit (BlackJack) / select RED (Roulette) / bet Horse 1 |
| **RIGHT** | D3 | Navigate right in menu / Stand (BlackJack) / select BLACK (Roulette) / bet Horse 2 |
| **Potentiometer** | A0 | Analog value input (number guessing, roulette pocket selection) |

In the **main menu**, LEFT/RIGHT cycle through the 8 games. UP launches the highlighted game. DOWN exits back to the menu from inside any game.

---

## 🎲 Games

### 1. Slots

A classic one-armed-bandit simulator.

- Press **UP** to pull the lever.
- Three random digits (0–9) are each "spun" through 20 rapid values before landing.
- **Win condition:** all three digits match.

### 2. Coin Flip

A simple 50/50 chance game with suspense animation.

- Press **UP** to flip.
- The result flickers between WIN/LOSE 25 times before settling.
- **Win condition:** random 50% chance.

### 3. BlackJack

A simplified single-player Blackjack against a computer dealer.

- Press **UP** to start and get your initial two-card total.
- Press **LEFT** to **Hit** (draw another card).
- Press **RIGHT** to **Stand** (end your turn; dealer plays automatically).
- Dealer draws until reaching 17 or above (standard casino rule).
- **Win condition:** your total > dealer's total without exceeding 21.

| Outcome | Result |
|---------|--------|
| Player > 21 | Bust — you lose |
| Player = 21 | Instant win |
| Dealer > 21 | You win |
| Player > Dealer | You win |
| Player ≤ Dealer | You lose |

### 4. Higher or Lower

A number-guessing game using the potentiometer.

- A secret number between 1 and 100 is generated.
- Turn the **potentiometer** to select your guess (mapped 0–100).
- Press **UP** to submit. The display tells you **Higher** or **Lower**.
- Keep guessing until you find it. Your total number of guesses is shown at the end.

### 5. Reaction Game

Tests your reaction speed.

- Press **UP** to start. The display shows `Wait...`
- After a random delay (2–6 seconds), `PRESS NOW!` appears.
- Hit **LEFT** as fast as possible.
- Your reaction time in milliseconds is shown, along with WIN (< 250 ms) or LOSE (≥ 250 ms).

### 6. Plinko

Inspired by the Price is Right Plinko board.

- Press **UP** to drop the ball.
- The ball falls through 4 rows of pegs, drifting left or right at each row.
- It lands in one of 5 slots with different multipliers:

| Slot | 1 | 2 | 3 | 4 | 5 |
|------|---|---|---|---|---|
| Multiplier | **×5** | ×2 | ×1 | ×2 | **×5** |

- Edges pay most; the centre pays least.

### 7. Horse Betting

A two-horse race with randomised momentum.

- Press **LEFT** to bet on Horse 1, **RIGHT** to bet on Horse 2.
- Both horses move across the 16-character display. A horse's chance of advancing each tick is biased by a *momentum* mechanic — if it fails to move, its probability increases until it eventually does.
- First horse to cross position 15 wins.
- **Win condition:** your chosen horse reaches the finish line first.

### 8. Roulette

A simplified roulette with colour + pocket selection.

- Press **UP** to enter the game.
- Choose a colour: **LEFT** for RED, **RIGHT** for BLACK.
- Turn the **potentiometer** to select a pocket number (1–36). Press **UP** to confirm.
- The wheel spins with a slowing animation before revealing the result.

| Outcome | Result |
|---------|--------|
| Colour + number both match | **JACKPOT!** |
| Colour or number matches | **CONGRATS!** (partial win) |
| Neither matches | You lose |

---

## 🏗️ Architecture

The sketch uses a lightweight OOP pattern:

```
Game (abstract base class)
 ├── SlotsGame
 ├── CoinFlip
 ├── BlackJack
 ├── HighOrLow
 ├── ReactionGame
 ├── Plinko
 ├── HorseBetting
 └── Roulette

GameManager
 ├── Holds array of game names
 ├── Tracks current selected game (currGame index)
 ├── Dispatches to game.run() on UP press
 └── Tracks player money (uint32_t, starts at 100)
```

Each `Game` subclass implements two pure virtual methods:

```cpp
virtual const char* name() const = 0;  // shown in the menu
virtual void run() = 0;                // full game loop
```

The `GameManager::mainLoop()` handles menu navigation and delegates to each game. A second `INFO` enum tracks which game is active so the info LCD can display contextual tips (currently stubbed, ready for expansion).

---

## ⚠️ Known Limitations & TODOs

- **Second LCD address** — `infoLCD` uses address `0x26` (marked as temporary in code). Verify your module's solder-jumper config or change the address in `main.ino` line 13.
- **Money system** — `GameManager` tracks a `money` balance but individual games do not yet deduct or award it. Integration is a planned next step.
- **Sound** — `playWinSound()` and `playLoseSound()` are declared in the base class but not yet implemented. A piezo buzzer on a PWM pin is the intended addition.
- **Info LCD tips** — The `showTips()` switch block is stubbed with empty strings, ready to be filled with per-game hints.
- **Reaction game** — There is no anti-cheat for pressing LEFT before the prompt appears; early presses will record a very fast (invalid) time.

---

## 📄 License

This project is open-source. Feel free to fork, remix, and build your own gaming box!
