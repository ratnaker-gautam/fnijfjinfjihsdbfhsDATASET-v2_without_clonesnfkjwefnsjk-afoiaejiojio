//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];
int newgrid[HEIGHT][WIDTH];

void init_grid() {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void display_grid() {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (grid[i][j] == 0) {
        printf(" ");
      } else {
        printf("*");
      }
    }
    printf("\n");
  }
}

void update_grid() {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      int count = 0;

      if (i > 0 && j > 0 && grid[i - 1][j - 1] == 1) count++;
      if (i > 0 && grid[i - 1][j] == 1) count++;
      if (i > 0 && j < WIDTH - 1 && grid[i - 1][j + 1] == 1) count++;
      if (j > 0 && grid[i][j - 1] == 1) count++;
      if (j < WIDTH - 1 && grid[i][j + 1] == 1) count++;
      if (i < HEIGHT - 1 && j > 0 && grid[i + 1][j - 1] == 1) count++;
      if (i < HEIGHT - 1 && grid[i + 1][j] == 1) count++;
      if (i < HEIGHT - 1 && j < WIDTH - 1 && grid[i + 1][j + 1] == 1) count++;

      if (grid[i][j] == 1) {
        if (count < 2 || count > 3) newgrid[i][j] = 0;
        else newgrid[i][j] = 1;
      } else {
        if (count == 3) newgrid[i][j] = 1;
        else newgrid[i][j] = 0;
      }
    }
  }

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = newgrid[i][j];
    }
  }
}

int main() {
  int i;

  srand(time(NULL));
  init_grid();

  for (i = 0; i < 100; i++) {
    display_grid();
    update_grid();
  }

  return 0;
}