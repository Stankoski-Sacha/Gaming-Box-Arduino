#include <LiquidCrystal_I2C.h>
#include <Wire.h>

// The buttons and their pin number
constexpr uint8_t LEFTBUTTON = 2;
constexpr uint8_t RIGHTBUTTON = 3;
constexpr uint8_t UPBUTTON = 4;
constexpr uint8_t DOWNBUTTON = 5;
constexpr uint8_t POT = A0;

// The screens
LiquidCrystal_I2C gameLCD(0x27, 16, 2);
LiquidCrystal_I2C infoLCD(0x26 /* Temporary until I find a solution*/, 16, 2); // Inactive for now

// For the info LCD
enum class INFO {
  NONE, SLOTS, COINFLIP, BLACKJACK, HIGHLOW, REACTION, PLINKO, HORSEBETTING, ROULETTE
};

// Virtual class to inherit for others 
class Game {
public:
  virtual const char* name() const = 0;   
  virtual void run() = 0;   

  // TODO Here for the sounds
  virtual void playWinSound() {}
  virtual void playLoseSound() {}
  
  virtual ~Game() = default;
};

// Game 1 : slots 
class SlotsGame : Game {
private:
  int pullANumber(int cursorX, int cursorY) {
    int randNum{};
    for (auto i{0}; i <= 20; i++) {
      randNum = random(0, 10);
      gameLCD.setCursor(cursorX, cursorY);
      gameLCD.print(randNum);  
      gameLCD.print(" ");   
      delay(50);
    }

    return randNum;
  }

  const char* getResult(bool isWinner) {
    return (isWinner) ? "Winner" : "Lost :(";
  }

public:
  SlotsGame() = default;

  const char* name() const override {
    return "Slots";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Welcome to Slots"));

      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      delay(100);
      
      if (digitalRead(UPBUTTON) == LOW) {
        gameLCD.clear();
        
        int n1 = pullANumber(3, 0);
        int n2 = pullANumber(6, 0);
        int n3 = pullANumber(9, 0);

        gameLCD.setCursor(0, 1);  
        bool win = n1 == n2 && n2 == n3;

        gameLCD.print(getResult(win));

        delay(2000);  
        gameLCD.clear();
      }
    }
  }

};

// Game 2 : coin flip
class CoinFlip : Game {
private:
  bool PlayTheGame() {
    return random(2);
  }
  
public:
  CoinFlip() = default;

  const char* name() const override {
    return "Coin Flip";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Coin Flip"));

      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      if (digitalRead(UPBUTTON) == LOW) {
        gameLCD.clear();
        gameLCD.setCursor(7, 0);

        auto suspense = 25;
        auto result = false;
        while (suspense) {
          result = PlayTheGame();

          gameLCD.clear();
          gameLCD.setCursor(3, 0);
          
          gameLCD.print((result) ? "WIN" : "LOSE");

          delay(25);

          suspense--;
        }

        gameLCD.setCursor(3, 1);
        gameLCD.print((result) ? "You Win" : "You lose");
        delay(2000);

        gameLCD.clear();
      }
    }
  }
};

// Game 3 : BlackJack
class BlackJack : Game {
private:
  int getCard() const {
    return random(1, 11); // Return between 1 and 10
  }

  int getDealerTotal() const {
    auto curr = getCard() + getCard();

    while (true) {
      if (curr < 17) {
        curr += getCard();
        continue;
      }

      break;
    }

    return curr;
  }

public:
  BlackJack() = default;

  const char* name() const override {
    return "Black Jack";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
begin_blackjack:
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("BlackJack : "));
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      if (digitalRead(UPBUTTON) == LOW) {
        gameLCD.clear();

        int pTotal = getCard() + getCard();

        while (true) {
          gameLCD.setCursor(0, 0);
          gameLCD.print("Your Total : " + String(pTotal));
          gameLCD.setCursor(0, 1);
          gameLCD.print(F("L->Hit, R->Stand"));

          if (digitalRead(LEFTBUTTON) == LOW) {
            pTotal += getCard();
            if (pTotal > 21) {
              gameLCD.clear();
              gameLCD.setCursor(0, 0);
              gameLCD.print(F("You got over 21"));
              gameLCD.setCursor(0, 1);
              gameLCD.print(F("You lost :("));
              delay(1000);
              goto begin_blackjack;
            }

            if (pTotal == 21) {
              gameLCD.clear();
              gameLCD.setCursor(0, 0);
              gameLCD.print(F("You got 21"));
              gameLCD.setCursor(0, 1);
              gameLCD.print(F("You WIN GGS"));
              delay(1000);
              goto begin_blackjack;
            }
          }

          if (digitalRead(RIGHTBUTTON) == LOW) {
            // Stop the game and let the dealer show the total
            delay(1000);
            break;
          }
        }

        int dTotal = getDealerTotal();

        gameLCD.clear();
        gameLCD.setCursor(0, 0);

        gameLCD.print("Your Total: " + String(pTotal));

        gameLCD.setCursor(0, 1);
        gameLCD.print("Dealer Total: " + String(dTotal));

        delay(1000);

        gameLCD.clear();

        gameLCD.setCursor(0, 0);

        if (dTotal > 21) {
          gameLCD.print(F("You won GGs"));
        } else {
          gameLCD.print((pTotal > dTotal) ? "You won ggs" : "You lost");
        }

        delay(2000);
        gameLCD.clear();
      }
    }
  }
};

// Game 4 : Higher or Lower
class HighOrLow : Game {
private:
  int getNum() const {
    return random(1, 101);
  }

public:
  HighOrLow() = default;

  const char* name() const override {
    return "Higher or Lower";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Higher or Lower : "));
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      if (digitalRead(UPBUTTON) == LOW) {
        gameLCD.clear();

        int toGuess = getNum();
        size_t guesses = 0;

        while (true) {
          delay(100);
          auto guess = min(analogRead(POT) / 6, 100);
          gameLCD.clear();
          gameLCD.setCursor(0, 0);
          gameLCD.print(F("Guess a number :"));
          gameLCD.setCursor(0, 1);
          gameLCD.print(guess);

          if (digitalRead(UPBUTTON) == LOW) {
            gameLCD.clear();
            gameLCD.setCursor(0, 0);
            if (guess > toGuess) {
              gameLCD.print(F("Lower"));
              guesses++;
              delay(1000);
            } else if (guess < toGuess) {
              gameLCD.print(F("Higher"));
              delay(1000);
              guesses++;
            } else if (guess == toGuess) {
              gameLCD.print(F("Congrats you won"));
              guesses++;
              delay(2500);
              break;
            }
          }
        }

        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        gameLCD.print("You won in " + String(guesses));

        delay(2000);
        gameLCD.clear();
      }
    }
  }
};

// Game 5 : Reaction Game
class ReactionGame : Game {
private:

public:
  ReactionGame() = default;

  const char* name() const override {
    return "Reaction Game";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Reaction Game : "));
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      if (digitalRead(UPBUTTON) == LOW) {
        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        gameLCD.print("Wait...");
        gameLCD.setCursor(0, 1);

        uint32_t randomTime = random(2000, 6000);
        delay(randomTime);

        gameLCD.print("PRESS NOW!");

        auto startTime = millis();

        while (digitalRead(LEFTBUTTON) != LOW) {}

        auto endTime = millis();

        auto timeTaken = endTime - startTime;

        gameLCD.clear();
        gameLCD.setCursor(0, 0);

        gameLCD.print(F("Reaction Time :"));

        gameLCD.setCursor(0, 1);
        gameLCD.print(String(timeTaken) + " -> " + ((timeTaken > 250) ? "LOSE" : "WIN"));

        delay(2000);
        gameLCD.clear();
      }
    }
  }
};

// Game 6 : Plinko
class Plinko : Game {
private:
  // Ball falls through 4 rows of pegs, drifting left or right each row
  // Returns a slot index 0-4 (5 possible landing slots)
  int dropBall() {
    int pos = 2; // Start in the middle (0-4 range)
    for (auto i = 0; i < 4; i++) {
      pos += (random(2) == 0) ? -1 : 1;
      pos = constrain(pos, 0, 4);
    }
    return pos;
  }

  // Multipliers for each of the 5 slots: edges pay most, center pays least
  int getMultiplier(int slot) {
    const int multipliers[5] = { 5, 2, 1, 2, 5 };
    return multipliers[slot];
  }

  void showAnimation(int finalSlot) {
    int pos = 2;
    int delayTime = 80;

    for (auto row = 0; row < 4; row++) {
      gameLCD.clear();
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Dropping ball.."));

      // Show ball position on row 1 as a marker along 5 positions
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("[_ _ _ _ _]"));

      gameLCD.setCursor(1 + pos * 2, 1);
      gameLCD.print(F("O"));

      delay(delayTime);
      delayTime += 400;

      pos += (random(2) == 0) ? -1 : 1;
      pos = constrain(pos, 0, 4);
    }

    // Show final slot
    gameLCD.clear();
    gameLCD.setCursor(0, 0);
    gameLCD.print(F("Landed slot: "));
    gameLCD.print(finalSlot + 1); // 1-indexed for the player

    gameLCD.setCursor(0, 1);
    gameLCD.print(F("Mult: x"));
    gameLCD.print(getMultiplier(finalSlot));

    delay(2000);
    gameLCD.clear();
  }

public:
  Plinko() = default;

  const char* name() const override {
    return "Plinko";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Plinko:         "));
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      if (digitalRead(UPBUTTON) == LOW) {
        while (digitalRead(UPBUTTON) == LOW) { delay(50); } // debounce

        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        gameLCD.print(F("Dropping..."));
        delay(800);

        int slot = dropBall();
        int mult = getMultiplier(slot);

        showAnimation(slot);

        gameLCD.setCursor(0, 0);
        if (mult >= 5) {
          gameLCD.print(F("JACKPOT! x5!"));
        } else if (mult >= 2) {
          gameLCD.print(F("Nice! x2"));
        } else {
          gameLCD.print(F("x1 - Try again"));
        }

        gameLCD.setCursor(0, 1);
        gameLCD.print(F("Slot: "));
        gameLCD.print(slot + 1);

        delay(2500);
        gameLCD.clear();
      }
    }
  }
};


// Game 7 : Horse Betting 
class HorseBetting : Game {
private:
  bool moveTheHorse(int bias) {
    return (min(50 + bias, 100)) > random(0, 101);
  }

  void displayHorse(uint8_t line, uint8_t pos, uint8_t horseName) {
    gameLCD.setCursor(0, line);

    for (auto i = 0; i < pos; i++) { gameLCD.print(" "); }
    gameLCD.print(horseName);
  }

  void playRound() {
    gameLCD.clear();
    int horseSelected = 0;

    // Horse selection
    while (true) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Bet on horse 1/2"));
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("L->H1, R->H2"));

      if (digitalRead(LEFTBUTTON) == LOW) { horseSelected = 1; break; }
      if (digitalRead(RIGHTBUTTON) == LOW) { horseSelected = 2; break; }
    }

    // Race
    gameLCD.clear();
    int h1pos = 0, h2pos = 0;
    int bias1 = 0, bias2 = 0;
    uint32_t turn = 0;

    while (true) {
      if (moveTheHorse(bias1)) { h1pos++; bias1 = 0; }
      else bias1 += 10;

      if (moveTheHorse(bias2)) { h2pos++; bias2 = 0; }
      else bias2 += 10;

      displayHorse(0, h1pos, 1);
      displayHorse(1, h2pos, 2);

      delay(50);
      turn++;

      if (h1pos >= 15 || h2pos >= 15) break;
    }

    // Result
    gameLCD.clear();
    gameLCD.setCursor(0, 0);
    bool tie = h1pos >= 15 && h2pos >= 15;
    if (tie) {
      gameLCD.print(F("Its a tie!"));
    } else {
      int winner = (h1pos >= 15) ? 1 : 2;
      gameLCD.print("Horse " + String(winner) + " wins!");
      gameLCD.setCursor(0, 1);
      gameLCD.print(winner == horseSelected ? "You won!" : "You lost!");
    }
    delay(3000);
    gameLCD.clear();
  }


public:
  HorseBetting() = default;

  const char* name() const override {
    return "Horse Betting";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Horse Betting :"));
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      if (digitalRead(UPBUTTON) == LOW) {
        while (digitalRead(UPBUTTON) == LOW) { delay(50); }
        playRound();
      }
    }
  }
};

// Last Game : Roulette
class Roulette : Game {
private:
  enum class Color { RED, BLACK };
  
  Color getColor() const {
    return static_cast<Color>(random(0, 2));
  }

  const char* colorToStr(Color c) const {
    return (c == Color::RED) ? "RED" : "BLACK";
  }

  int getPot() const {
    return random(1, 37);
  }

  void printAnimation(Color finalColor, int finalPot) {
    auto delayAnim = 20;
    for (auto i{0}; i <= 20; i++) {
      gameLCD.clear();
      gameLCD.setCursor(0, 0);

      gameLCD.print(String(colorToStr(getColor())) + " -> " + String(getPot()));

      delay(delayAnim);
      delayAnim += 30;
    }

    gameLCD.clear();
    gameLCD.print(String(colorToStr(finalColor)) + " -> " + String(finalPot));

    delay(2000);
  }

public:
  Roulette() = default;

  const char* name() const override {
    return "Roulette";
  }

  void run() override {
    while (digitalRead(DOWNBUTTON) != LOW) {
      gameLCD.setCursor(0, 0);
      gameLCD.print(F("Roulette :      "));
      gameLCD.setCursor(0, 1);
      gameLCD.print(F("UP->Play D->Quit"));

      if (digitalRead(UPBUTTON) == LOW) {
        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        gameLCD.print(F("Select RED/BLACK"));
        gameLCD.setCursor(0, 1);
        gameLCD.print(F("L->RED R->BLACK"));

        Color chosenColor;
        int chosenPot;

        while (true) {
          if (digitalRead(LEFTBUTTON) == LOW) {
            gameLCD.clear();
            gameLCD.setCursor(0, 0);
            gameLCD.print(F("Selected RED"));
            chosenColor = Color::RED;
            delay(1500);
            break;
          }

          if (digitalRead(RIGHTBUTTON) == LOW) {
            gameLCD.clear();
            gameLCD.setCursor(0, 0);
            gameLCD.print(F("Selected BLACK"));
            chosenColor = Color::BLACK;
            delay(1500);
            break;
          }
        }

        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        gameLCD.print(F("Select the pot :"));
        gameLCD.setCursor(0, 1);

        while (true) {
          auto pot = min(analogRead(POT) / 18, 36);

          delay(100);
          gameLCD.setCursor(0, 1);
          gameLCD.print("Selected : " + String(pot));

          if (digitalRead(UPBUTTON) == LOW) {
            gameLCD.clear();
            chosenPot = pot;

            gameLCD.setCursor(0, 0);
            gameLCD.print("Selected pot : " + String(chosenPot));
            delay(2000);
            break;
          }
        }

        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        gameLCD.print(F("Let's spin!"));
        delay(1000);

        Color randomColor = getColor();
        int randomPot = getPot();

        printAnimation(randomColor, randomPot);

        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        
        bool jackpot = randomColor == chosenColor && randomPot == chosenPot;
        bool normalWin = randomColor == chosenColor || randomPot == chosenPot;

        if (jackpot) {
          gameLCD.print(F("JACKPOT!!!!"));
        } else if (normalWin) {
          gameLCD.print(F("CONGRATS!!!"));
        } else {
          gameLCD.print(F("You lose retry ?"));
        }
        
        delay(2500);
        gameLCD.clear();
      }
    }
  }
};

void setup() {

  // Init the first gameLCD
  gameLCD.init();
  gameLCD.backlight();
  gameLCD.setCursor(0, 0);

  // Init the second infoLCD
  infoLCD.init();
  infoLCD.backlight();
  infoLCD.setCursor(0, 0);

  // Set the random seed for actual RNG
  randomSeed(analogRead(1));

  // Set the mode for the DPad
  pinMode(UPBUTTON, INPUT_PULLUP);
  pinMode(LEFTBUTTON, INPUT_PULLUP);
  pinMode(RIGHTBUTTON, INPUT_PULLUP);
  pinMode(DOWNBUTTON, INPUT_PULLUP);
}

// One time created objects for the game manager

// One time created objects for the games
SlotsGame slots{};
CoinFlip coin_flip{};
BlackJack blackjack{};
HighOrLow higher_lower{};
ReactionGame reaction_game{};
Plinko plinko{};
HorseBetting umamusume{};
Roulette roulette{};

/* Here is the variable for the current game played 
and the current selected game for the preview on the infoLCD */
INFO info = INFO::NONE;

// Game Manager Class to store data
class GameManager {
private:
  uint32_t money = 100;
  size_t currGame = 0;
  const char* gameLists[8] = {
    slots.name(), coin_flip.name(), 
    blackjack.name(), higher_lower.name(),
    reaction_game.name(), plinko.name(), 
    umamusume.name(), roulette.name()
  };

public:
  void printMoney() {
    infoLCD.setCursor(0, 0);
    infoLCD.print("Money: " + String(money));
  }

  void showTips() {
    infoLCD.setCursor(0, 1);
    switch (info) {
      case INFO::SLOTS: 
        infoLCD.print(""); break;

      case INFO::COINFLIP:
        infoLCD.print(""); break;

      case INFO::BLACKJACK:
        infoLCD.print(""); break;

      case INFO::HIGHLOW:
        infoLCD.print(""); break;

      case INFO::REACTION:
        infoLCD.print(""); break;

      case INFO::PLINKO:
        infoLCD.print(""); break;

      case INFO::HORSEBETTING:
        infoLCD.print(""); break;

      case INFO::ROULETTE:
        infoLCD.print(""); break;
      default:
        break;
    }
  }

  uint32_t getMoney() const {
    return money;
  }

  void setMoney(uint32_t nMoney) {
    money = nMoney;
  }

  void mainLoop() {
    info = INFO::NONE;
    size_t lastGame = -1; // Force the first redraw
    while (digitalRead(DOWNBUTTON) != LOW) {

      if (lastGame != currGame) {
        gameLCD.clear();
        gameLCD.setCursor(0, 0);
        gameLCD.print(F("Select a game :")); 
        gameLCD.setCursor(0, 1);
        gameLCD.print(gameLists[currGame]);

        lastGame = currGame;
      }

      delay(100);
      
      if (digitalRead(UPBUTTON) == LOW) {
        while (digitalRead(UPBUTTON) == LOW)
        delay(50);

        switch (currGame) {
          case 0:
                        info = INFO::SLOTS; 
            slots.run(); 
            break;

          case 1:
            info = INFO::COINFLIP;
            coin_flip.run();
            break;

          case 2:
            info = INFO::BLACKJACK;
            blackjack.run(); 
            break;

          case 3:
            info = INFO::HIGHLOW;
            higher_lower.run(); 
            break;

          case 4:
            info = INFO::REACTION;
            reaction_game.run(); 
            break;

          case 5:
            info = INFO::PLINKO;
            plinko.run(); 
            break;

          case 6:
            info = INFO::HORSEBETTING;
            umamusume.run(); 
            break;

          case 7:
            info = INFO::ROULETTE;
            roulette.run(); 
            break;

          default:
            break;
        }
      } 

      if (digitalRead(LEFTBUTTON) == LOW) {
        delay(50);

        while (digitalRead(LEFTBUTTON) == LOW); // wait for release
        if (currGame == 0) { currGame = 7; continue; }
        currGame--;
      }
    
      if (digitalRead(RIGHTBUTTON) == LOW) {
        delay(50);
        while (digitalRead(RIGHTBUTTON) == LOW); // wait for release
        if (currGame == 7) { currGame = 0; continue; }
        currGame++;
      }
    }    
  }
};

// Game manager object
GameManager gameManager{};

void loop() {
  gameManager.mainLoop();
}

