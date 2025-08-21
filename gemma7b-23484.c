//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

typedef struct invader_s {
  int x, y;
  int dx, dy;
  char direction;
} invader_t;

invader_t invaders[ROWS][COLS];

void initialize_invasions() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      invaders[r][c].x = c;
      invaders[r][c].y = r;
      invaders[r][c].dx = 1;
      invaders[r][c].dy = 0;
      invaders[r][c].direction = 'R';
    }
  }
}

void move_invasions() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      switch (invaders[r][c].direction) {
        case 'R':
          invaders[r][c].x++;
          break;
        case 'L':
          invaders[r][c].x--;
          break;
        case 'U':
          invaders[r][c].y--;
          break;
        case 'D':
          invaders[r][c].y++;
          break;
      }
    }
  }
}

void draw_invasions() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      if (invaders[r][c].x >= COLS - 1) {
        invaders[r][c].direction = 'L';
      } else if (invaders[r][c].x <= 0) {
        invaders[r][c].direction = 'R';
      }
      printf("%c ", invaders[r][c].x);
    }
    printf("\n");
  }
}

int main() {
  initialize_invasions();
  move_invasions();
  draw_invasions();

  return 0;
}