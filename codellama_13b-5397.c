//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: peaceful
// Game of Life in a peaceful style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 1
#define DEAD 0

int grid[HEIGHT][WIDTH];

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void update_grid() {
  int new_grid[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;
      for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
          if (x == 0 && y == 0) continue;
          int neighbor_i = (i + x + HEIGHT) % HEIGHT;
          int neighbor_j = (j + y + WIDTH) % WIDTH;
          if (grid[neighbor_i][neighbor_j] == ALIVE) neighbors++;
        }
      }
      if (grid[i][j] == ALIVE) {
        new_grid[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
      } else {
        new_grid[i][j] = (neighbors == 3) ? ALIVE : DEAD;
      }
    }
  }
  memcpy(grid, new_grid, sizeof(grid));
}

int main() {
  srand(time(NULL));
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }
  while (1) {
    print_grid();
    update_grid();
  }
  return 0;
}