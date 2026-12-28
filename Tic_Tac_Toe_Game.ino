/*
Tic-Tac-Toe Game
Made by Thomas Hung
12/27/2026
A Tic-Tac-Toe Game made using a WS2812B 16x16 RGB LED Matrix & Joystick.
*/

// only one of these or none of these should be true
bool rot180deg = false; // turn to false if your joystick is oriented differently.
bool rot90cw = false;
bool rot90ccw = true;

#include <FastLED.h>

// CONFIGURATION
#define DATA_PIN 6
#define NUM_LEDS 256

CRGB leds[NUM_LEDS];

// MECHANICS
char board[3][3] = {
  {' ', ' ', ' '},
  {' ', ' ', ' '},
  {' ', ' ', ' '}
};

int cursorX = 1;
int cursorY = 1;

char currentPlayer = 'O';
bool vsBot = false;
bool gameOver = false;

int menuSelection = 0; // 0 = PvP, 1 = PvB
int difficulty = 0;    // 0 = Easy, 1 = Medium, 2 = Hard

bool modeConfirmed = false;
bool difficultySelection = false;

bool buttonPressed = false;

unsigned long lastButtonTime = 0;

unsigned long lastMoveTime = 0;
const int moveDelay = 200;

bool isDraw = false;
int winningLine = -1;

// PINS
const int xPin = A6;
const int yPin = A7;
const int potPin = A0;
const int swPin = 2;
const int buzzPin = A2;

int XY(int x, int y) {
  if (x % 2 == 0) {
    return x * 16 + y;
  } else {
    return x * 16 + (15 - y);
  }
}

void pixel(int x, int y, CRGB color) {
  if (x >= 0 && x < 16 && y >= 0 && y < 16) {
    leds[XY(x, y)] = color;
  }
}

void drawLetter(int x, int y, char letter, CRGB color) {

  const byte P[7] = {
    0b11110,
    0b10001,
    0b10001,
    0b11110,
    0b10000,
    0b10000,
    0b10000
  };
  const byte B[7] = {
    0b11110,
    0b10001,
    0b10001,
    0b11110,
    0b10001,
    0b10001,
    0b11110
  };
  const byte E[7] = {
    0b11111,
    0b10000,
    0b10000,
    0b11110,
    0b10000,
    0b10000,
    0b11111
  };
  const byte M[7] = {
    0b10001,
    0b11011,
    0b10101,
    0b10101,
    0b10001,
    0b10001,
    0b10001
  };
  const byte H[7] = {
    0b10001,
    0b10001,
    0b10001,
    0b11111,
    0b10001,
    0b10001,
    0b10001
  };

  const byte* pattern;

  if (letter == 'P') pattern = P;
  else if (letter == 'B') pattern = B;
  else if (letter == 'E') pattern = E;
  else if (letter == 'M') pattern = M;
  else if (letter == 'H') pattern = H;
  else pattern = B;

  for (int row = 0; row < 7; row++) {
    for (int col = 0; col < 5; col++) {

      bool pixelOn = pattern[row] & (1 << (4 - col));

      if (pixelOn) {
        pixel(x + col, y + row, color);
      }
    }
  }
}

void drawMenu() {
  FastLED.clear();

  drawLetter(1, 4, 'P',
    menuSelection == 0 ? CRGB::Green : CRGB(0, 0, 80));

  drawLetter(10, 4, 'B',
    menuSelection == 1 ? CRGB::Green : CRGB(0, 0, 80));

  FastLED.show();
}

void drawDifficultyMenu() {
  FastLED.clear();

  drawLetter(0, 4, 'E',
    difficulty == 0 ? CRGB::Green : CRGB(0, 0, 80));

  drawLetter(5, 4, 'M',
    difficulty == 1 ? CRGB::Green : CRGB(0, 0, 80));

  drawLetter(11, 4, 'H',
    difficulty == 2 ? CRGB::Green : CRGB(0, 0, 80));

  FastLED.show();
}

void drawMark(int col, int row, char mark) {

  int starts[3] = {0, 6, 11};
  int ends[3] = {4, 9, 15};

  int startX = starts[col] + (ends[col] - starts[col] + 1 - 3) / 2;
  int startY = starts[row] + (ends[row] - starts[row] + 1 - 3) / 2;

  const byte X[3] = {
    0b101,
    0b010,
    0b101
  };

  const byte O[3] = {
    0b111,
    0b101,
    0b111
  };

  const byte* pattern = (mark == 'X') ? X : O;

  CRGB color = (mark == 'X') ? CRGB::Red : CRGB(0, 150, 255);

  for (int y = 0; y < 3; y++) {
    for (int x = 0; x < 3; x++) {

      if (pattern[y] & (1 << (2 - x))) {
        pixel(startX + x, startY + y, color);
      }

    }
  }
}

void highlightWinningLine() {
  int cells[8][3][2] = {
    {{0,0}, {1,0}, {2,0}}, // Top row
    {{0,1}, {1,1}, {2,1}}, // Middle row
    {{0,2}, {1,2}, {2,2}}, // Bottom row
    {{0,0}, {0,1}, {0,2}}, // Left column
    {{1,0}, {1,1}, {1,2}}, // Middle column
    {{2,0}, {2,1}, {2,2}}, // Right column
    {{0,0}, {1,1}, {2,2}}, // Diagonal
    {{2,0}, {1,1}, {0,2}}  // Other diagonal
  };

  if (winningLine < 0 || winningLine > 7) return;

  for (int i = 0; i < 3; i++) {
    int col = cells[winningLine][i][0];
    int row = cells[winningLine][i][1];

    int starts[3] = {0, 6, 11};
    int ends[3] = {4, 9, 15};

    int x1 = starts[col];
    int x2 = ends[col];
    int y1 = starts[row];
    int y2 = ends[row];

    for (int x = x1; x <= x2; x++) {
      pixel(x, y1, CRGB::Yellow);
      pixel(x, y2, CRGB::Yellow);
    }

    for (int y = y1; y <= y2; y++) {
      pixel(x1, y, CRGB::Yellow);
      pixel(x2, y, CRGB::Yellow);
    }
  }
}

void drawGameBoard() {
  FastLED.clear();

  int starts[3] = {0, 6, 11};
  int ends[3] = {4, 9, 15};

  int x1 = starts[cursorX];
  int x2 = ends[cursorX];
  int y1 = starts[cursorY];
  int y2 = ends[cursorY];

  // Draw selected cell outline
  for (int x = x1; x <= x2; x++) {
    pixel(x, y1, CRGB::Green);
    pixel(x, y2, CRGB::Green);
  }

  for (int y = y1; y <= y2; y++) {
    pixel(x1, y, CRGB::Green);
    pixel(x2, y, CRGB::Green);
  }

  // Draw grid separators
  for (int i = 0; i < 16; i++) {
    pixel(5, i, CRGB::Blue);
    pixel(10, i, CRGB::Blue);
    pixel(i, 5, CRGB::Blue);
    pixel(i, 10, CRGB::Blue);
  }

  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {

      if (board[row][col] != ' ') {
        drawMark(col, row, board[row][col]);
      }

    }
  }
  if (gameOver && !isDraw) {
    highlightWinningLine();
  }
  FastLED.show();
}

char checkWinner() {
  // Horizontal lines
  for (int i = 0; i < 3; i++) {
    if (board[i][0] != ' ' &&
        board[i][0] == board[i][1] &&
        board[i][1] == board[i][2]) {

      winningLine = i;
      return board[i][0];
    }
  }

  // Vertical lines
  for (int i = 0; i < 3; i++) {
    if (board[0][i] != ' ' &&
        board[0][i] == board[1][i] &&
        board[1][i] == board[2][i]) {

      winningLine = i + 3;
      return board[0][i];
    }
  }

  // Diagonal: top-left to bottom-right
  if (board[0][0] != ' ' &&
      board[0][0] == board[1][1] &&
      board[1][1] == board[2][2]) {

    winningLine = 6;
    return board[0][0];
  }

  // Diagonal: top-right to bottom-left
  if (board[0][2] != ' ' &&
      board[0][2] == board[1][1] &&
      board[1][1] == board[2][0]) {

    winningLine = 7;
    return board[0][2];
  }

  return ' ';
}

bool checkDraw() {
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      if (board[row][col] == ' ') {
        return false;
      }
    }
  }

  return true;
}

void playWinMelody() {
  int melody[] = {
    523, 659, 784, 1047,
    784, 1047, 1175, 1047
  };

  int durations[] = {
    350, 350, 350, 650,
    350, 350, 350, 1000
  };

  for (int i = 0; i < 8; i++) {
    tone(buzzPin, melody[i]);
    delay(durations[i]);
    noTone(buzzPin);
    delay(50);
  }
}

void easyBotMove() {
  int emptyCells[9][2];
  int count = 0;

  // Find every empty cell
  for (int y = 0; y < 3; y++) {
    for (int x = 0; x < 3; x++) {

      if (board[y][x] == ' ') {
        emptyCells[count][0] = x;
        emptyCells[count][1] = y;
        count++;
      }

    }
  }

  // Choose a random empty cell
  if (count > 0) {
    int choice = random(count);

    int x = emptyCells[choice][0];
    int y = emptyCells[choice][1];

    board[y][x] = 'X';
  }
}

void mediumBotMove() {
  for (int y = 0; y < 3; y++) {
    for (int x = 0; x < 3; x++) {

      if (board[y][x] == ' ') {
        board[y][x] = 'X';

        if (checkWinner() == 'X') {
          return;
        }

        board[y][x] = ' ';
      }
    }
  }

  for (int y = 0; y < 3; y++) {
    for (int x = 0; x < 3; x++) {

      if (board[y][x] == ' ') {
        board[y][x] = 'O';

        if (checkWinner() == 'O') {
          board[y][x] = 'X';
          return;
        }

        board[y][x] = ' ';
      }
    }
  }
  easyBotMove();
}

int evaluateBoard() {

  char winner = checkWinner();

  if (winner == 'X') {
    return 10;
  }

  if (winner == 'O') {
    return -10;
  }

  if (checkDraw()) {
    return 0;
  }

  return 99;
}

int minimax(bool isMaximizing) {

  // Check whether the game has ended
  int score = evaluateBoard();

  if (score != 99) {
    return score;
  }

  // Decide whose move we're simulating
  char simulatedPlayer = isMaximizing ? 'X' : 'O';

  // X wants the highest score; O wants the lowest
  int bestScore = isMaximizing ? -1000 : 1000;

  // Try every empty cell
  for (int y = 0; y < 3; y++) {
    for (int x = 0; x < 3; x++) {

      if (board[y][x] == ' ') {

        // Make a simulated move
        board[y][x] = simulatedPlayer;

        // Explore the next player's possibilities
        int result = minimax(!isMaximizing);

        // Undo the simulated move
        board[y][x] = ' ';

        // Keep the best result
        if (isMaximizing && result > bestScore) {
          bestScore = result;
        }

        else if (!isMaximizing && result < bestScore) {
          bestScore = result;
        }
      }
    }
  }

  return bestScore;
}

void hardBotMove() {

  int bestScore = -1000;
  int bestX = -1;
  int bestY = -1;

  // Try every empty cell
  for (int y = 0; y < 3; y++) {
    for (int x = 0; x < 3; x++) {

      if (board[y][x] == ' ') {

        board[y][x] = 'X';

        // Imagine O's response and all future moves
        int score = minimax(false);

        // Restore the board
        board[y][x] = ' ';

        // Save the best move
        if (score > bestScore) {
          bestScore = score;
          bestX = x;
          bestY = y;
        }
      }
    }
  }

  // Actually place X in the chosen position
  if (bestX != -1) {
    board[bestY][bestX] = 'X';
  }
}

void handlePlacement() {
  if (gameOver) return;

  // Wait for button release
  if (digitalRead(swPin) == HIGH) {
    buttonPressed = false;
    return;
  }

  // Register one press
  if (buttonPressed || millis() - lastButtonTime < 200) {
    return;
  }

  buttonPressed = true;
  lastButtonTime = millis();

  // Don't overwrite an occupied cell
  if (board[cursorY][cursorX] != ' ') {
    return;
  }

  board[cursorY][cursorX] = currentPlayer;

  char winner = checkWinner();

  if (winner != ' ') {
    gameOver = true;
    drawGameBoard();
    playWinMelody();
    return;
  }

  // Check for a draw
  if (checkDraw()) {
    isDraw = true;
    gameOver = true;
    drawGameBoard();
    return;
  }

  // PvB mode
  if (vsBot) {
    if (difficulty == 0) {
      easyBotMove();
    }
    else if (difficulty == 1) {
      mediumBotMove();
    }
    else if (difficulty == 2) {
      hardBotMove();
    }

    char botWinner = checkWinner();

    if (botWinner != ' ') {
      gameOver = true;
      drawGameBoard();
      playWinMelody();
      return;
    }

    if (checkDraw()) {
      isDraw = true;
      gameOver = true;
      drawGameBoard();
      return;
    }
  }

  // PvP mode
  else {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
  }

  drawGameBoard();
}

void handleCursorMovement() {
  if (gameOver) return;

  if (millis() - lastMoveTime < moveDelay) return;

  int xValue = analogRead(xPin);
  int yValue = analogRead(yPin);

  int nextX = cursorX;
  int nextY = cursorY;

  if (xValue < 123) {
    if (rot180deg) nextX++;
    else if (rot90cw) nextY--;
    else if (rot90ccw) nextY++;
    else nextX--;
  }
  else if (xValue > 900) {
    if (rot180deg) nextX--;
    else if (rot90cw) nextY++;
    else if (rot90ccw) nextY--;
    else nextX++;
  }
  else if (yValue < 123) {
    if (rot180deg) nextY++;
    else if (rot90cw) nextX++;
    else if (rot90ccw) nextX--;
    else nextY--;
  }
  else if (yValue > 900) {
    if (rot180deg) nextY--;
    else if (rot90cw) nextX--;
    else if (rot90ccw) nextX++;
    else nextY++;
  }
  else {
    return;
  }

  if (nextX >= 0 && nextX <= 2 &&
      nextY >= 0 && nextY <= 2) {

    cursorX = nextX;
    cursorY = nextY;

    lastMoveTime = millis();
    drawGameBoard();
  }
}

void setup() {
  pinMode(xPin, INPUT);
  pinMode(yPin, INPUT);
  pinMode(potPin, INPUT);
  pinMode(swPin, INPUT_PULLUP);

  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);

  int potVal = analogRead(potPin);
  FastLED.setBrightness(map(potVal, 0, 1023, 0, 255));
  drawMenu();
}

void loop() {

  // GAME
  if (modeConfirmed) {
    handleCursorMovement();
    handlePlacement();
    return;
  }

  int yValue = analogRead(yPin);

  // DIFFICULTY MENU
  if (difficultySelection) {

    if (yValue < 123 && difficulty > 0) {
      difficulty--;
      drawDifficultyMenu();
      delay(200);
    }
    else if (yValue > 900 && difficulty < 2) {
      difficulty++;
      drawDifficultyMenu();
      delay(200);
    }

    if (digitalRead(swPin) == LOW && !buttonPressed &&
        millis() - lastButtonTime > 200) {

      buttonPressed = true;
      lastButtonTime = millis();

      currentPlayer = 'O';
      modeConfirmed = true;
      drawGameBoard();
    }

    if (digitalRead(swPin) == HIGH) {
      buttonPressed = false;
    }

    return;
  }

  // GAME MODE MENU
  if (yValue < 123 && menuSelection != 0) {
    menuSelection = 0;
    drawMenu();
  }
  else if (yValue > 900 && menuSelection != 1) {
    menuSelection = 1;
    drawMenu();
  }

  if (digitalRead(swPin) == LOW && !buttonPressed &&
      millis() - lastButtonTime > 200) {

    buttonPressed = true;
    lastButtonTime = millis();

    vsBot = (menuSelection == 1);

    if (vsBot) {
      difficultySelection = true;
      difficulty = 0;
      drawDifficultyMenu();
    }
    else {
      currentPlayer = 'O';
      modeConfirmed = true;
      drawGameBoard();
    }
  }

  if (digitalRead(swPin) == HIGH) {
    buttonPressed = false;
  }
}
