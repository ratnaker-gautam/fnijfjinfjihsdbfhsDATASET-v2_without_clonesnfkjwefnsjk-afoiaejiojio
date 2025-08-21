//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

typedef struct invader {
  int x, y, dir, speed;
} Invader;

Invader invaders[ROWS][COLS];

void initializeInvaders() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      invaders[r][c].x = c;
      invaders[r][c].y = r;
      invaders[r][c].dir = 1;
      invaders[r][c].speed = 1;
    }
  }
}

void moveInvaders() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      switch (invaders[r][c].dir) {
        case 1:
          invaders[r][c].x++;
          break;
        case 2:
          invaders[r][c].x--;
          break;
        case 3:
          invaders[r][c].y++;
          break;
        case 4:
          invaders[r][c].y--;
          break;
      }

      if (invaders[r][c].x >= COLS - 1) {
        invaders[r][c].dir = 2;
      } else if (invaders[r][c].x <= 0) {
        invaders[r][c].dir = 1;
      }

      if (invaders[r][c].y >= ROWS - 1) {
        // Game over!
        printf("Game Over!\n");
        exit(0);
      }
    }
  }
}

int main() {
  initializeInvaders();

  while (1) {
    moveInvaders();
  }

  return 0;
}