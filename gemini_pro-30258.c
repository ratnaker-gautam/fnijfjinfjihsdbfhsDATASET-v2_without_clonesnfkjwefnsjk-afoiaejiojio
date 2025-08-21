//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d", grid[i][j]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i < 0 || x + i >= HEIGHT) continue;
      if (y + j < 0 || y + j >= WIDTH) continue;
      if (grid[x + i][y + j]) count++;
    }
  }
  return count;
}

void update_grid() {
  int new_grid[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (grid[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}

int main() {
  init_grid();
  print_grid();

  for (int i = 0; i < 100; i++) {
    update_grid();
    print_grid();
  }

  return 0;
}