//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];
int next_grid[HEIGHT][WIDTH];

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

void update_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int x = (i + k + HEIGHT) % HEIGHT;
          int y = (j + l + WIDTH) % WIDTH;
          neighbors += grid[x][y];
        }
      }
      if (grid[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          next_grid[i][j] = 1;
        } else {
          next_grid[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          next_grid[i][j] = 1;
        } else {
          next_grid[i][j] = 0;
        }
      }
    }
  }
  memcpy(grid, next_grid, sizeof(grid));
}

int main() {
  memset(grid, 0, sizeof(grid));

  grid[10][10] = 1;
  grid[10][11] = 1;
  grid[10][12] = 1;

  grid[11][10] = 1;
  grid[11][12] = 1;

  grid[12][10] = 1;
  grid[12][11] = 1;
  grid[12][12] = 1;

  print_grid();

  while (1) {
    update_grid();
    print_grid();
    usleep(100000);
  }

  return 0;
}