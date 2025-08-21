//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

char screen[HEIGHT][WIDTH];
int paddleX = WIDTH / 2, paddleY = HEIGHT - 2, paddleW = 10;
int ballX = WIDTH / 2, ballY = HEIGHT / 2, ballVX = 1, ballVY = -1;
int bricks[HEIGHT / 2][WIDTH];
int score = 0;
int lives = 3;

void init() {
  int i, j;
  for (i = 0; i < HEIGHT; i++)
    for (j = 0; j < WIDTH; j++)
      screen[i][j] = ' ';
  for (i = 0; i < HEIGHT / 2; i++)
    for (j = 0; j < WIDTH; j++)
      bricks[i][j] = 1;
}

void draw() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++)
      printf("%c", screen[i][j]);
    printf("\n");
  }
  printf("Score: %d Lives: %d\n", score, lives);
}

void update() {
  int i, j;
  ballX += ballVX;
  ballY += ballVY;
  if (ballX < 0 || ballX >= WIDTH) {
    ballVX = -ballVX;
  }
  if (ballY < 0) {
    ballVY = -ballVY;
  } else if (ballY >= HEIGHT) {
    lives--;
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
  }
  if (ballX >= paddleX && ballX <= paddleX + paddleW && ballY == paddleY - 1) {
    ballVY = -ballVY;
  }
  for (i = 0; i < HEIGHT / 2; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (bricks[i][j] && ballX >= j && ballX <= j + 1 && ballY >= i && ballY <= i + 1) {
        ballVY = -ballVY;
        bricks[i][j] = 0;
        score++;
      }
    }
  }
}

void input() {
  char c;
  if (read(0, &c, 1) == 1) {
    if (c == 'a' && paddleX > 0) {
      paddleX--;
    } else if (c == 'd' && paddleX + paddleW < WIDTH) {
      paddleX++;
    }
  }
}

int main() {
  struct termios t;
  tcgetattr(0, &t);
  t.c_lflag &= ~ICANON & ~ECHO;
  tcsetattr(0, TCSANOW, &t);
  srand(time(NULL));
  init();
  while (lives > 0 && score < HEIGHT / 2 * WIDTH) {
    draw();
    input();
    update();
    usleep(100000);
  }
  tcgetattr(0, &t);
  t.c_lflag |= ICANON | ECHO;
  tcsetattr(0, TCSANOW, &t);
  if (score == HEIGHT / 2 * WIDTH) {
    printf("You win!\n");
  } else {
    printf("Game over!\n");
  }
  return 0;
}