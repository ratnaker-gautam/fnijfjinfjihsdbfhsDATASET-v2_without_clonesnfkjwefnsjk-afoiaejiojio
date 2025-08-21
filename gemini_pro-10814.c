//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int grid[ROWS][COLS];

void init_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", grid[i][j] ? 'X' : ' ');
    }
    printf("\n");
  }
}

void move_invaders() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j]) {
        if (rand() % 2) {
          grid[i][j] = 0;
          grid[i + 1][j] = 1;
        }
      }
    }
  }
}

int main() {
  srand(time(NULL));
  init_grid();

  while (1) {
    print_grid();
    move_invaders();
    sleep(1);
  }

  return 0;
}