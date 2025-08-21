//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 10

typedef struct Ball {
  int x;
  int y;
  int dx;
  int dy;
} Ball;

Ball ball;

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

void moveBall() {
  ball.x += ball.dx;
  ball.y += ball.dy;

  if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x < 0) {
    ball.dx *= -1;
  }

  if (ball.y >= BOARD_SIZE - BALL_SIZE || ball.y < 0) {
    ball.dy *= -1;
  }
}

int main() {
  ball.x = 2;
  ball.y = 2;
  ball.dx = 1;
  ball.dy = 1;

  while (1) {
    drawBoard();
    moveBall();

    if (ball.x == BOARD_SIZE - BALL_SIZE || ball.x == 0) {
      ball.dy *= -1;
    }

    if (ball.y == BOARD_SIZE - BALL_SIZE) {
      printf("Game Over!");
      break;
    }

    sleep(0.1);
  }

  return 0;
}