//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 50
#define GENERATIONS 100

int grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf(grid[i][j] ? "█" : " ");
    }
    printf("\n");
  }
}

void update_grid() {
  int new_grid[GRID_SIZE][GRID_SIZE];

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int neighbors = 0;
      for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
          if (x == 0 && y == 0) {
            continue;
          }
          int neighbor_x = (i + x + GRID_SIZE) % GRID_SIZE;
          int neighbor_y = (j + y + GRID_SIZE) % GRID_SIZE;
          neighbors += grid[neighbor_x][neighbor_y];
        }
      }

      if (grid[i][j] && (neighbors < 2 || neighbors > 3)) {
        new_grid[i][j] = 0;
      } else if (!grid[i][j] && neighbors == 3) {
        new_grid[i][j] = 1;
      } else {
        new_grid[i][j] = grid[i][j];
      }
    }
  }

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}

int main() {
  srand(time(NULL));
  init_grid();

  for (int i = 0; i < GENERATIONS; i++) {
    printf("\nGeneration %d\n", i + 1);
    print_grid();
    update_grid();
  }

  return 0;
}