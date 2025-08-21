//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 20

int main() {
  // Initialize the grid
  int grid[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Print the initial grid
  printf("Initial grid:\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Run the game loop
  int generations = 10;
  for (int g = 0; g < generations; g++) {
    // Create a new grid to store the next generation
    int nextGen[ROWS][COLS];

    // Iterate over each cell in the grid
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        // Count the number of live neighbors
        int neighbors = 0;
        for (int di = -1; di <= 1; di++) {
          for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) {
              continue;
            }
            int ni = (i + di + ROWS) % ROWS;
            int nj = (j + dj + COLS) % COLS;
            neighbors += grid[ni][nj];
          }
        }

        // Apply the rules of the Game of Life
        if (grid[i][j] == 1) {
          if (neighbors < 2 || neighbors > 3) {
            nextGen[i][j] = 0;
          } else {
            nextGen[i][j] = 1;
          }
        } else {
          if (neighbors == 3) {
            nextGen[i][j] = 1;
          } else {
            nextGen[i][j] = 0;
          }
        }
      }
    }

    // Copy the new grid over the old grid
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        grid[i][j] = nextGen[i][j];
      }
    }

    // Print the grid
    printf("Generation %d:\n", g + 1);
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }
  }

  return 0;
}