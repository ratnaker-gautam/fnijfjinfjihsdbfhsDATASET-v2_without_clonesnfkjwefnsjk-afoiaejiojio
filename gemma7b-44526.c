//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

typedef struct invader_s {
  int x;
  int y;
  int direction;
} invader_t;

invader_t invaders[ROWS][COLS] = {{
  {0, 0, 1},
  {1, 0, 1},
  {2, 0, 1},
  {3, 0, 1},
  {4, 0, 1}
}};

void draw_invaders() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      if (invaders[r][c].direction == 1) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_invaders() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      switch (invaders[r][c].direction) {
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

int main() {
  srand(time(NULL));

  while (1) {
    draw_invaders();
    move_invaders();

    if (invaders[0][0].x >= COLS - 1) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}