//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define PLAYER_INIT_X 2
#define PLAYER_INIT_Y 2
#define BALL_INIT_X 2
#define BALL_INIT_Y 2

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

typedef struct Paddle {
  int x;
  int y;
  int speed;
} Paddle;

Ball ball;
Paddle paddle;

void initializeGame() {
  srand(time(NULL));
  ball.x = BALL_INIT_X;
  ball.y = BALL_INIT_Y;
  ball.dx = rand() % 2 - 1;
  ball.dy = rand() % 2 - 1;
  paddle.x = PLAYER_INIT_X;
  paddle.y = PLAYER_INIT_Y;
  paddle.speed = 5;
}

void moveBall() {
  ball.x += ball.dx * paddle.speed * 0.01f;
  ball.y += ball.dy * paddle.speed * 0.01f;

  if (ball.x < 0 || ball.x >= BOARD_SIZE - 1) {
    ball.dx *= -1;
  }

  if (ball.y < 0 || ball.y >= BOARD_SIZE - 1) {
    ball.dy *= -1;
  }
}

void movePaddle() {
  int direction = 0;

  if (paddle.speed > 0) {
    direction = 1;
  } else if (paddle.speed < 0) {
    direction = -1;
  }

  switch (direction) {
    case LEFT:
      paddle.x--;
      break;
    case RIGHT:
      paddle.x++;
      break;
  }

  if (paddle.x < 0) {
    paddle.x = 0;
  }

  if (paddle.x >= BOARD_SIZE - 1) {
    paddle.x = BOARD_SIZE - 1;
  }
}

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == ball.x && y == ball.y) {
        printf("O ");
      } else if (x == paddle.x && y == paddle.y) {
        printf("P ");
      } else {
        printf(". ");
      }
    }

    printf("\n");
  }
}

int main() {
  initializeGame();

  while (1) {
    moveBall();
    movePaddle();
    drawBoard();

    if (ball.x == paddle.x && ball.y == paddle.y) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}