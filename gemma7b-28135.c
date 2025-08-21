//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
  int x, y;
  char direction;
} Ball;

Ball ball;

void drawBoard() {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      if (ball.x == c && ball.y == r) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void moveBall() {
  switch (ball.direction) {
    case 'r':
      ball.x++;
      break;
    case 'l':
      ball.x--;
      break;
    case 'u':
      ball.y--;
      break;
    case 'd':
      ball.y++;
      break;
  }
}

int main() {
  ball.x = 2;
  ball.y = 2;
  ball.direction = 'r';

  drawBoard();

  while (!checkWin() && !checkLoss()) {
    moveBall();
    drawBoard();
  }

  printf("Game Over!");

  return 0;
}

void checkWin() {
  if (ball.x == BOARD_SIZE - 1) {
    return 1;
  }
  return 0;
}

void checkLoss() {
  if (ball.x == -1) {
    return 1;
  }
  return 0;
}