//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 20
#define MAX_COLS 40

typedef struct invader {
  int x, y;
  char direction;
} invader_t;

invader_t invaders[MAX_ROWS][MAX_COLS];

void init_invaders() {
  for (int r = 0; r < MAX_ROWS; r++) {
    for (int c = 0; c < MAX_COLS; c++) {
      invaders[r][c].x = -1;
      invaders[r][c].y = -1;
      invaders[r][c].direction = '\0';
    }
  }
}

void move_invaders() {
  for (int r = 0; r < MAX_ROWS; r++) {
    for (int c = 0; c < MAX_COLS; c++) {
      switch (invaders[r][c].direction) {
        case 'r':
          invaders[r][c].x++;
          break;
        case 'l':
          invaders[r][c].x--;
          break;
        case 'u':
          invaders[r][c].y--;
          break;
        case 'd':
          invaders[r][c].y++;
          break;
      }
    }
  }
}

void draw_invaders() {
  for (int r = 0; r < MAX_ROWS; r++) {
    for (int c = 0; c < MAX_COLS; c++) {
      if (invaders[r][c].x != -1 && invaders[r][c].y != -1) {
        printf("%c ", invaders[r][c].x, invaders[r][c].y);
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  init_invaders();
  move_invaders();
  draw_invaders();

  return 0;
}