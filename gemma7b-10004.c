//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 20

int main() {
  int grid[GRID_SIZE][GRID_SIZE] = {{0}};
  int x, y, i, j, k, l;

  // Seed the RNG
  srand(time(NULL));

  // Create a random grid
  for (x = 0; x < GRID_SIZE; x++) {
    for (y = 0; y < GRID_SIZE; y++) {
      grid[x][y] = rand() % 2;
    }
  }

  // Print the grid
  for (x = 0; x < GRID_SIZE; x++) {
    for (y = 0; y < GRID_SIZE; y++) {
      printf("%d ", grid[x][y]);
    }
    printf("\n");
  }

  // Simulate life
  for (k = 0; k < 20; k++) {
    for (x = 0; x < GRID_SIZE; x++) {
      for (y = 0; y < GRID_SIZE; y++) {
        int neighbors = 0;
        for (i = -1; i <= 1; i++) {
          for (j = -1; j <= 1; j++) {
            if (grid[x + i][y + j] == 1) {
              neighbors++;
            }
          }
        }

        if (grid[x][y] == 1 && neighbors < 2) {
          grid[x][y] = 0;
        } else if (grid[x][y] == 0 && neighbors == 3) {
          grid[x][y] = 1;
        }
      }
    }

    // Print the grid
    for (x = 0; x < GRID_SIZE; x++) {
      for (y = 0; y < GRID_SIZE; y++) {
        printf("%d ", grid[x][y]);
      }
      printf("\n");
    }
  }

  return 0;
}