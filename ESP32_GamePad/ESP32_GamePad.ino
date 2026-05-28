#include <Wire.h>
#include <U8g2lib.h>

// ============= DISPLAY & PINS =============
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

#define JOY_X    35
#define JOY_Y    34
#define JOY_SW   27

// ============= GAME STATE =============
enum GameState {
  STATE_MENU,
  STATE_SNAKE,
  STATE_BREAKOUT,
  STATE_PACMAN,
  STATE_DONKEYKONG,
  STATE_GAME_OVER
};

GameState currentState = STATE_MENU;
int menuSelection = 0;
unsigned long lastButtonPress = 0;
#define DEBOUNCE_DELAY 150

int centerX = 0;
int centerY = 0;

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

// ============= PACMAN GAME =============
#define PM_GRID_SIZE 4
#define PM_GRID_W 32
#define PM_GRID_H 16

int pacmanX = 16;
int pacmanY = 8;
int pacmanDirX = 1;
int pacmanDirY = 0;
int pacmanNextDirX = 1;
int pacmanNextDirY = 0;
int pacmanScore = 0;
int pellets[32][16];
int ghostX[2] = {5, 25};
int ghostY[2] = {5, 5};
unsigned long lastPMMove = 0;

// ============= DONKEY KONG GAME =============
#define DK_PLAYER_WIDTH 4
#define DK_PLAYER_HEIGHT 6
#define DK_PLATFORM_HEIGHT 4

int dkPlayerX = 60;
int dkPlayerY = 55;
int dkPlayerVelY = 0;
int dkJumping = 0;
int dkScore = 0;
int dkBarrels[5][2];
int dkBarrelCount = 0;
unsigned long lastDKMove = 0;
int dkDonkeyX = 10;

// ============= JOYSTICK INPUT =============
void calibrateJoystick() {
  long sx = 0;
  long sy = 0;

  for (int i = 0; i < 25; i++) {
    sx += analogRead(JOY_X);
    sy += analogRead(JOY_Y);
    delay(10);
  }

  centerX = sx / 25;
  centerY = sy / 25;
}

void readJoystick(int &dirX, int &dirY) {
  int xVal = analogRead(JOY_X);
  int yVal = analogRead(JOY_Y);

  int dx = xVal - centerX;
  int dy = yVal - centerY;

  int threshold = 700;

  dirX = 0;
  dirY = 0;

  if (abs(dx) > abs(dy)) {
    if (dx > threshold) {
      dirX = 1;
    }
    else if (dx < -threshold) {
      dirX = -1;
    }
  } else {
    if (dy > threshold) {
      dirY = 1;
    }
    else if (dy < -threshold) {
      dirY = -1;
    }
  }
}

bool isJoystickPressed() {
  return digitalRead(JOY_SW) == LOW;
}

// ============= MENU SCREEN =============
void drawMenu() {
  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_logisoso16_tf);
  u8g2.drawStr(8, 20, "GamePad");

  u8g2.setFont(u8g2_font_6x12_tf);

  for (int i = 0; i < 4; i++) {
    int yPos = 32 + (i * 8);
    if (menuSelection == i) {
      u8g2.setDrawColor(1);
      u8g2.drawBox(0, yPos - 7, 128, 10);
      u8g2.setDrawColor(0);
    }

    switch(i) {
      case 0: u8g2.drawStr(10, yPos, "SNAKE"); break;
      case 1: u8g2.drawStr(10, yPos, "BREAKOUT"); break;
      case 2: u8g2.drawStr(10, yPos, "PACMAN"); break;
      case 3: u8g2.drawStr(10, yPos, "DONKEY KONG"); break;
    }

    u8g2.setDrawColor(1);
  }

  u8g2.sendBuffer();
}

void menuLogic() {
  int dirX = 0, dirY = 0;
  readJoystick(dirX, dirY);

  if (dirY < 0 && menuSelection > 0) {
    menuSelection--;
  }
  else if (dirY > 0 && menuSelection < 3) {
    menuSelection++;
  }

  if (isJoystickPressed() && millis() - lastButtonPress > DEBOUNCE_DELAY) {
    lastButtonPress = millis();
    switch(menuSelection) {
      case 0:
        currentState = STATE_SNAKE;
        initSnakeGame();
        break;
      case 1:
        currentState = STATE_BREAKOUT;
        initBreakoutGame();
        break;
      case 2:
        currentState = STATE_PACMAN;
        initPacmanGame();
        break;
      case 3:
        currentState = STATE_DONKEYKONG;
        initDonkeyKongGame();
        break;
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
  readJoystick(dirX, dirY);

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
        return;
      }
    }

    if (snake[0].x == snakeFoodX && snake[0].y == snakeFoodY) {
      if (snakeLength < MAX_SNAKE) snakeLength++;
      score++;
      if (snakeSpeed > 40) snakeSpeed -= 2;
      spawnSnakeFood();
    }
  }

  if (gameOver && isJoystickPressed()) {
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
  readJoystick(dirX, dirY);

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
    }

    if (ballY >= paddleY - 4 && ballY <= paddleY + 4 &&
        ballX >= paddleX && ballX <= paddleX + PADDLE_WIDTH) {
      ballDirY *= -1;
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
          }
        }
      }
    }
  }

  if (gameOver && isJoystickPressed()) {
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

// ============= PACMAN GAME =============
void initPacmanGame() {
  pacmanX = 16;
  pacmanY = 8;
  pacmanDirX = 1;
  pacmanDirY = 0;
  pacmanScore = 0;
  gameOver = false;
  lastPMMove = millis();

  ghostX[0] = 5;
  ghostY[0] = 5;
  ghostX[1] = 25;
  ghostY[1] = 5;

  for (int x = 0; x < PM_GRID_W; x++) {
    for (int y = 0; y < PM_GRID_H; y++) {
      pellets[x][y] = 1;
    }
  }
}

void pacmanLogic() {
  int dirX = 0, dirY = 0;
  readJoystick(dirX, dirY);

  if (dirX != 0) {
    pacmanNextDirX = dirX;
    pacmanNextDirY = 0;
  } else if (dirY != 0) {
    pacmanNextDirX = 0;
    pacmanNextDirY = dirY;
  }

  if (millis() - lastPMMove > 100) {
    lastPMMove = millis();

    pacmanDirX = pacmanNextDirX;
    pacmanDirY = pacmanNextDirY;

    pacmanX += pacmanDirX;
    pacmanY += pacmanDirY;

    if (pacmanX < 0) pacmanX = PM_GRID_W - 1;
    if (pacmanX >= PM_GRID_W) pacmanX = 0;
    if (pacmanY < 0) pacmanY = PM_GRID_H - 1;
    if (pacmanY >= PM_GRID_H) pacmanY = 0;

    if (pellets[pacmanX][pacmanY] == 1) {
      pellets[pacmanX][pacmanY] = 0;
      pacmanScore++;
    }

    for (int i = 0; i < 2; i++) {
      if (pacmanX == ghostX[i] && pacmanY == ghostY[i]) {
        gameOver = true;
        return;
      }

      if (random(0, 2) == 0) {
        if (ghostX[i] < pacmanX) ghostX[i]++;
        else if (ghostX[i] > pacmanX) ghostX[i]--;
      } else {
        if (ghostY[i] < pacmanY) ghostY[i]++;
        else if (ghostY[i] > pacmanY) ghostY[i]--;
      }

      if (ghostX[i] < 0) ghostX[i] = PM_GRID_W - 1;
      if (ghostX[i] >= PM_GRID_W) ghostX[i] = 0;
      if (ghostY[i] < 0) ghostY[i] = PM_GRID_H - 1;
      if (ghostY[i] >= PM_GRID_H) ghostY[i] = 0;
    }
  }

  if (gameOver && isJoystickPressed()) {
    currentState = STATE_MENU;
    menuSelection = 0;
  }
}

void drawPacmanGame() {
  u8g2.clearBuffer();

  u8g2.drawFrame(0, 0, 128, 62);

  for (int x = 0; x < PM_GRID_W; x++) {
    for (int y = 0; y < PM_GRID_H; y++) {
      if (pellets[x][y] == 1) {
        int px = x * PM_GRID_SIZE + 2;
        int py = y * PM_GRID_SIZE + 2;
        u8g2.drawPixel(px, py);
      }
    }
  }

  int pmx = pacmanX * PM_GRID_SIZE;
  int pmy = pacmanY * PM_GRID_SIZE;
  u8g2.drawBox(pmx + 1, pmy + 1, PM_GRID_SIZE - 1, PM_GRID_SIZE - 1);

  for (int i = 0; i < 2; i++) {
    int gx = ghostX[i] * PM_GRID_SIZE;
    int gy = ghostY[i] * PM_GRID_SIZE;
    u8g2.drawFrame(gx + 1, gy + 1, PM_GRID_SIZE - 1, PM_GRID_SIZE - 1);
  }

  u8g2.setFont(u8g2_font_5x8_tf);
  char buf[20];
  sprintf(buf, "Score:%d", pacmanScore);
  u8g2.drawStr(2, 63, buf);

  if (gameOver) {
    u8g2.setFont(u8g2_font_logisoso16_tf);
    u8g2.drawStr(22, 35, "GAME OVER");
  }

  u8g2.sendBuffer();
}

// ============= DONKEY KONG GAME =============
void initDonkeyKongGame() {
  dkPlayerX = 60;
  dkPlayerY = 55;
  dkPlayerVelY = 0;
  dkJumping = 0;
  dkScore = 0;
  gameOver = false;
  lastDKMove = millis();
  dkDonkeyX = 10;
  dkBarrelCount = 0;

  for (int i = 0; i < 5; i++) {
    dkBarrels[i][0] = -10;
    dkBarrels[i][1] = 10;
  }
}

void donkeyKongLogic() {
  int dirX = 0, dirY = 0;
  readJoystick(dirX, dirY);

  if (dirX < 0 && dkPlayerX > 10) dkPlayerX -= 2;
  if (dirX > 0 && dkPlayerX < 110) dkPlayerX += 2;

  if (isJoystickPressed() && !dkJumping && millis() - lastButtonPress > DEBOUNCE_DELAY) {
    dkJumping = 1;
    dkPlayerVelY = -8;
    lastButtonPress = millis();
  }

  if (millis() - lastDKMove > 40) {
    lastDKMove = millis();

    if (dkJumping) {
      dkPlayerY += dkPlayerVelY;
      dkPlayerVelY += 1;

      if (dkPlayerY >= 55) {
        dkPlayerY = 55;
        dkJumping = 0;
        dkPlayerVelY = 0;
      }
    }

    if (dkBarrelCount < 3 && random(0, 30) == 0) {
      dkBarrels[dkBarrelCount][0] = dkDonkeyX;
      dkBarrels[dkBarrelCount][1] = 10;
      dkBarrelCount++;
    }

    for (int i = 0; i < dkBarrelCount; i++) {
      dkBarrels[i][0] += 1;
      dkBarrels[i][1] += 1;

      if (dkBarrels[i][0] > 120) {
        dkBarrels[i][0] = -10;
        dkScore++;
      }

      if (abs(dkBarrels[i][0] - dkPlayerX) < 8 && abs(dkBarrels[i][1] - dkPlayerY) < 8) {
        gameOver = true;
      }
    }
  }

  if (gameOver && isJoystickPressed()) {
    currentState = STATE_MENU;
    menuSelection = 0;
  }
}

void drawDonkeyKongGame() {
  u8g2.clearBuffer();

  u8g2.drawFrame(0, 0, 128, 62);

  u8g2.drawBox(0, 56, 128, 4);
  u8g2.drawBox(0, 40, 128, 4);
  u8g2.drawBox(0, 24, 128, 4);

  u8g2.drawBox(dkDonkeyX, 8, 8, 8);

  u8g2.drawBox(dkPlayerX, dkPlayerY, DK_PLAYER_WIDTH, DK_PLAYER_HEIGHT);

  for (int i = 0; i < dkBarrelCount; i++) {
    u8g2.drawDisc(dkBarrels[i][0], dkBarrels[i][1], 2);
  }

  u8g2.setFont(u8g2_font_5x8_tf);
  char buf[20];
  sprintf(buf, "Score:%d", dkScore);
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

  delay(1500);
}

// ============= SETUP =============
void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);

  u8g2.begin();

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  randomSeed(analogRead(36));
  calibrateJoystick();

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

    case STATE_PACMAN:
      pacmanLogic();
      drawPacmanGame();
      break;

    case STATE_DONKEYKONG:
      donkeyKongLogic();
      drawDonkeyKongGame();
      break;
  }

  delay(20);
}
