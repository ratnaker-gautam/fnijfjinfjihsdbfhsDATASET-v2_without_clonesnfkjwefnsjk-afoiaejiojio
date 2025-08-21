//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

typedef struct invader {
  int x;
  int y;
  int dir;
  int speed;
} invader;

invader invaders[ROWS][COLS];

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
    }
  }
}

void drawInvaders() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      if (invaders[r][c].x >= COLS - 1) invaders[r][c].dir = 2;
      if (invaders[r][c].x <= 0) invaders[r][c].dir = 1;
      if (invaders[r][c].y >= ROWS - 1) invaders[r][c].dir = 4;
      if (invaders[r][c].y <= 0) invaders[r][c].dir = 3;

      printf("%c ", invaders[r][c].x + 1);
    }
    printf("\n");
  }
}

int main() {
  initializeInvaders();

  for (int i = 0; i < 10; i++) {
    moveInvaders();
    drawInvaders();
  }

  return 0;
}