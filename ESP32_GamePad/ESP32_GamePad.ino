#include <Wire.h>
#include <U8g2lib.h>

// ============= DISPLAY & PINS =============
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

#define BTN_UP    32
#define BTN_DOWN  33
#define BTN_LEFT  25
#define BTN_RIGHT 26
#define BUZZER    13

// ============= GAME STATE =============
enum GameState {
  STATE_MENU,
  STATE_SNAKE,
  STATE_BREAKOUT,
  STATE_GAME_OVER
};

GameState currentState = STATE_MENU;
int menuSelection = 0;
unsigned long lastButtonPress = 0;
#define DEBOUNCE_DELAY 150

// ============= COMMON GAME VARS =============
int score = 0;
bool gameOver = false;

// ============= SNAKE GAME =============
#define GRID_SIZE 4
#define GRID_W 32
#define GRID_H 16
#define MAX_SNAKE 120

struct Segment {
  int x;
  int y;
};

Segment snake[MAX_SNAKE];
int snakeLength = 5;
int snakeDirX = 1;
int snakeDirY = 0;
int snakeNextDirX = 1;
int snakeNextDirY = 0;
int snakeFoodX = 0;
int snakeFoodY = 0;
unsigned long lastSnakeMove = 0;
int snakeSpeed = 90;

// ============= BREAKOUT GAME =============
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 4
#define BALL_SIZE 2
#define BRICK_WIDTH 8
#define BRICK_HEIGHT 4

int paddleX = 54;
int paddleY = 58;
int ballX = 64;
int ballY = 32;
int ballDirX = 1;
int ballDirY = -1;
int brickGrid[16][8];
int breakoutScore = 0;

// ============= SOUND EFFECTS =============
void beep(int freq, int duration) {
  ledcWriteTone(0, freq);
  delay(duration);
  ledcWriteTone(0, 0);
}

void beepSuccess() {
  beep(1000, 100);
}

void beepCollect() {
  beep(1200, 50);
}

void beepGameOver() {
  for (int i = 1000; i > 200; i -= 80) {
    ledcWriteTone(0, i);
    delay(20);
  }
  ledcWriteTone(0, 0);
}

// ============= BUTTON INPUT =============
void readButtons(int &dirX, int &dirY) {
  if (millis() - lastButtonPress < DEBOUNCE_DELAY) return;

  if (digitalRead(BTN_UP) == LOW) {
    dirY = -1;
    dirX = 0;
    lastButtonPress = millis();
  }
  else if (digitalRead(BTN_DOWN) == LOW) {
    dirY = 1;
    dirX = 0;
    lastButtonPress = millis();
  }
  else if (digitalRead(BTN_LEFT) == LOW) {
    dirX = -1;
    dirY = 0;
    lastButtonPress = millis();
  }
  else if (digitalRead(BTN_RIGHT) == LOW) {
    dirX = 1;
    dirY = 0;
    lastButtonPress = millis();
  }
}

bool isAnyButtonPressed() {
  return digitalRead(BTN_UP) == LOW || digitalRead(BTN_DOWN) == LOW ||
         digitalRead(BTN_LEFT) == LOW || digitalRead(BTN_RIGHT) == LOW;
}

// ============= MENU SCREEN =============
void drawMenu() {
  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_logisoso20_tf);
  u8g2.drawStr(5, 30, "GamePad");

  u8g2.setFont(u8g2_font_6x12_tf);

  if (menuSelection == 0) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, 38, 128, 12);
    u8g2.setDrawColor(0);
    u8g2.drawStr(10, 47, "SNAKE");
    u8g2.setDrawColor(1);
  } else {
    u8g2.drawStr(10, 47, "SNAKE");
  }

  if (menuSelection == 1) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, 52, 128, 12);
    u8g2.setDrawColor(0);
    u8g2.drawStr(10, 61, "BREAKOUT");
    u8g2.setDrawColor(1);
  } else {
    u8g2.drawStr(10, 61, "BREAKOUT");
  }

  u8g2.sendBuffer();
}

void menuLogic() {
  int tempX = 0, tempY = 0;
  readButtons(tempX, tempY);

  if (tempY < 0 && menuSelection > 0) {
    menuSelection--;
    beep(500, 50);
  }
  else if (tempY > 0 && menuSelection < 1) {
    menuSelection++;
    beep(500, 50);
  }

  if (digitalRead(BTN_RIGHT) == LOW && millis() - lastButtonPress < DEBOUNCE_DELAY + 200) {
    if (menuSelection == 0) {
      currentState = STATE_SNAKE;
      initSnakeGame();
      beep(800, 100);
    }
    else if (menuSelection == 1) {
      currentState = STATE_BREAKOUT;
      initBreakoutGame();
      beep(800, 100);
    }
    delay(300);
  }
}

// ============= SNAKE GAME =============
void initSnakeGame() {
  snakeLength = 5;
  snake[0] = {10, 8};
  snake[1] = {9, 8};
  snake[2] = {8, 8};
  snake[3] = {7, 8};
  snake[4] = {6, 8};

  snakeDirX = 1;
  snakeDirY = 0;
  snakeNextDirX = 1;
  snakeNextDirY = 0;

  score = 0;
  snakeSpeed = 90;
  gameOver = false;
  lastSnakeMove = millis();

  spawnSnakeFood();
}

void spawnSnakeFood() {
  bool valid = false;
  while (!valid) {
    valid = true;
    snakeFoodX = random(0, GRID_W);
    snakeFoodY = random(0, GRID_H);

    for (int i = 0; i < snakeLength; i++) {
      if (snake[i].x == snakeFoodX && snake[i].y == snakeFoodY) {
        valid = false;
      }
    }
  }
}

void snakeLogic() {
  int dirX = 0, dirY = 0;
  readButtons(dirX, dirY);

  if (dirX != 0) {
    snakeNextDirX = dirX;
    snakeNextDirY = 0;
  } else if (dirY != 0) {
    snakeNextDirX = 0;
    snakeNextDirY = dirY;
  }

  if (millis() - lastSnakeMove > snakeSpeed) {
    lastSnakeMove = millis();

    snakeDirX = snakeNextDirX;
    snakeDirY = snakeNextDirY;

    for (int i = snakeLength - 1; i > 0; i--) {
      snake[i] = snake[i - 1];
    }

    snake[0].x += snakeDirX;
    snake[0].y += snakeDirY;

    if (snake[0].x < 0) snake[0].x = GRID_W - 1;
    if (snake[0].x >= GRID_W) snake[0].x = 0;
    if (snake[0].y < 0) snake[0].y = GRID_H - 1;
    if (snake[0].y >= GRID_H) snake[0].y = 0;

    for (int i = 1; i < snakeLength; i++) {
      if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
        gameOver = true;
        beepGameOver();
        return;
      }
    }

    if (snake[0].x == snakeFoodX && snake[0].y == snakeFoodY) {
      if (snakeLength < MAX_SNAKE) snakeLength++;
      score++;
      if (snakeSpeed > 40) snakeSpeed -= 2;
      beepSuccess();
      spawnSnakeFood();
    }
  }

  if (gameOver && isAnyButtonPressed()) {
    currentState = STATE_MENU;
    menuSelection = 0;
  }
}

void drawSnakeGame() {
  u8g2.clearBuffer();

  u8g2.drawFrame(0, 0, 128, 62);

  for (int i = 0; i < snakeLength; i++) {
    int px = snake[i].x * GRID_SIZE;
    int py = snake[i].y * GRID_SIZE;

    if (i == 0) {
      u8g2.drawBox(px + 1, py + 1, GRID_SIZE - 1, GRID_SIZE - 1);
    } else {
      u8g2.drawFrame(px + 1, py + 1, GRID_SIZE - 1, GRID_SIZE - 1);
    }
  }

  int px = snakeFoodX * GRID_SIZE;
  int py = snakeFoodY * GRID_SIZE;
  u8g2.drawDisc(px + 2, py + 2, 2);

  u8g2.setFont(u8g2_font_5x8_tf);
  char buf[20];
  sprintf(buf, "Score:%d", score);
  u8g2.drawStr(2, 63, buf);

  if (gameOver) {
    u8g2.setFont(u8g2_font_logisoso16_tf);
    u8g2.drawStr(22, 35, "GAME OVER");
  }

  u8g2.sendBuffer();
}

// ============= BREAKOUT GAME =============
void initBreakoutGame() {
  paddleX = 54;
  ballX = 64;
  ballY = 32;
  ballDirX = 1;
  ballDirY = -1;
  breakoutScore = 0;
  gameOver = false;
  lastSnakeMove = millis();

  for (int i = 0; i < 16; i++) {
    for (int j = 0; j < 8; j++) {
      brickGrid[i][j] = 1;
    }
  }
}

void breakoutLogic() {
  int dirX = 0, dirY = 0;
  readButtons(dirX, dirY);

  if (dirX < 0 && paddleX > 10) paddleX -= 4;
  if (dirX > 0 && paddleX < 108) paddleX += 4;

  if (millis() - lastSnakeMove > 50) {
    lastSnakeMove = millis();

    ballX += ballDirX * 2;
    ballY += ballDirY * 2;

    if (ballX <= 4 || ballX >= 124) ballDirX *= -1;
    if (ballY <= 4) ballDirY *= -1;

    if (ballY >= 64) {
      gameOver = true;
      beepGameOver();
    }

    if (ballY >= paddleY - 4 && ballY <= paddleY + 4 &&
        ballX >= paddleX && ballX <= paddleX + PADDLE_WIDTH) {
      ballDirY *= -1;
      beepCollect();
    }

    for (int i = 0; i < 16; i++) {
      for (int j = 0; j < 8; j++) {
        if (brickGrid[i][j] == 1) {
          int bx = i * 8 + 4;
          int by = j * 4 + 6;

          if (ballX >= bx && ballX <= bx + BRICK_WIDTH &&
              ballY >= by && ballY <= by + BRICK_HEIGHT) {
            brickGrid[i][j] = 0;
            ballDirY *= -1;
            breakoutScore++;
            beepSuccess();
          }
        }
      }
    }
  }

  if (gameOver && isAnyButtonPressed()) {
    currentState = STATE_MENU;
    menuSelection = 0;
  }
}

void drawBreakoutGame() {
  u8g2.clearBuffer();

  u8g2.drawFrame(2, 2, 124, 62);

  u8g2.drawBox(paddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT);
  u8g2.drawDisc(ballX, ballY, BALL_SIZE);

  for (int i = 0; i < 16; i++) {
    for (int j = 0; j < 8; j++) {
      if (brickGrid[i][j] == 1) {
        int bx = i * 8 + 4;
        int by = j * 4 + 6;
        u8g2.drawFrame(bx, by, BRICK_WIDTH, BRICK_HEIGHT);
      }
    }
  }

  u8g2.setFont(u8g2_font_5x8_tf);
  char buf[20];
  sprintf(buf, "Score:%d", breakoutScore);
  u8g2.drawStr(2, 63, buf);

  if (gameOver) {
    u8g2.setFont(u8g2_font_logisoso16_tf);
    u8g2.drawStr(22, 35, "GAME OVER");
  }

  u8g2.sendBuffer();
}

// ============= INTRO SCREEN =============
void showIntroScreen() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_logisoso20_tf);
  u8g2.drawStr(8, 32, "GamePad");
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawStr(20, 50, "ESP32 Edition");
  u8g2.sendBuffer();

  beep(800, 80);
  delay(1500);
}

// ============= SETUP =============
void setup() {
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  u8g2.begin();

  ledcAttach(BUZZER, 5000, 8);
  randomSeed(analogRead(36));

  showIntroScreen();
  initSnakeGame();
  currentState = STATE_MENU;
  menuSelection = 0;
}

// ============= MAIN LOOP =============
void loop() {
  switch (currentState) {
    case STATE_MENU:
      menuLogic();
      drawMenu();
      break;

    case STATE_SNAKE:
      snakeLogic();
      drawSnakeGame();
      break;

    case STATE_BREAKOUT:
      breakoutLogic();
      drawBreakoutGame();
      break;
  }

  delay(20);
}
