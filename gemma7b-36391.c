//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

Ball ball;

void initializeBall() {
  ball.x = BOARD_SIZE / 2;
  ball.y = BOARD_SIZE / 2;
  ball.dx = rand() % 2 ? 1 : -1;
  ball.dy = rand() % 2 ? 1 : -1;
}

void moveBall() {
  ball.x += ball.dx * 0.1;
  ball.y += ball.dy * 0.1;

  if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= BALL_SIZE - 1) {
    ball.dx *= -1;
  }

  if (ball.y >= BOARD_SIZE - BALL_SIZE || ball.y <= BALL_SIZE - 1) {
    ball.dy *= -1;
  }
}

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == ball.x && y == ball.y) {
        printf("O ");
      } else {
        printf(". ");
      }
    }

    printf("\n");
  }
}

int main() {
  initializeBall();

  while (1) {
    moveBall();
    drawBoard();

    if (ball.x == BOARD_SIZE - BALL_SIZE || ball.x == BALL_SIZE - 1) {
      ball.dx *= -1;
    }

    if (ball.y == BOARD_SIZE - BALL_SIZE || ball.y == BALL_SIZE - 1) {
      ball.dy *= -1;
    }

    sleep(0.1);
  }
}