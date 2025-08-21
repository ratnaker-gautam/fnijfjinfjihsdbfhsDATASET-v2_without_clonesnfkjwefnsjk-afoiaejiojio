//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 10

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

invader invaders[ROWS][COLS];

void initializeInvaders() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      invaders[r][c].x = -1;
      invaders[r][c].y = -1;
      invaders[r][c].direction = 0;
    }
  }
}

void moveInvaders() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      switch (invaders[r][c].direction) {
        case 0:
          invaders[r][c].x++;
          break;
        case 1:
          invaders[r][c].x--;
          break;
        case 2:
          invaders[r][c].y++;
          break;
        case 3:
          invaders[r][c].y--;
          break;
      }
    }
  }
}

int main() {
  initializeInvaders();
  moveInvaders();

  return 0;
}