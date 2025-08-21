//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALLS 5
#define BOARD_SIZE 10

typedef struct Ball {
  int x, y, dx, dy;
} Ball;

Ball balls[MAX_BALLS];

void initializeBalls() {
  for (int i = 0; i < MAX_BALLS; i++) {
    balls[i].x = rand() % BOARD_SIZE;
    balls[i].y = rand() % BOARD_SIZE;
    balls[i].dx = rand() % 3 - 1;
    balls[i].dy = rand() % 3 - 1;
  }
}

void moveBalls() {
  for (int i = 0; i < MAX_BALLS; i++) {
    balls[i].x += balls[i].dx * 0.05;
    balls[i].y += balls[i].dy * 0.05;

    if (balls[i].x >= BOARD_SIZE || balls[i].x < 0) {
      balls[i].dx *= -1;
    }

    if (balls[i].y >= BOARD_SIZE || balls[i].y < 0) {
      balls[i].dy *= -1;
    }
  }
}

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      for (int i = 0; i < MAX_BALLS; i++) {
        if (balls[i].x == x && balls[i].y == y) {
          printf("O ");
        } else {
          printf(". ");
        }
      }
    }

    printf("\n");
  }
}

int main() {
  initializeBalls();

  while (1) {
    moveBalls();
    drawBoard();

    if (balls[0].x == balls[0].y) {
      printf("Game Over!");
      break;
    }

    sleep(1);
  }

  return 0;
}