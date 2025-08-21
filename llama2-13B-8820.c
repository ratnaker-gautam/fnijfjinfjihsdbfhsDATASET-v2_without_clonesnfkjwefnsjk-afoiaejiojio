//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 100

// Define the life functions
void life(int grid[GRID_SIZE][GRID_SIZE], int generation) {
  // Initialize the grid with random values
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() % 2) - 1;
    }
  }

  // Loop through generations
  for (int g = 0; g < 10; g++) {
    // Calculate the new state of each cell
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        int neighbors = 0;
        // Count the number of alive neighbors
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (k == 0 || l == 0) continue;
            if (grid[i + k][j + l] == 1) neighbors++;
          }
        }

        // Apply the rules
        if (grid[i][j] == 0 && neighbors == 3) {
          grid[i][j] = 1;
        } else if (grid[i][j] == 1 && neighbors < 2) {
          grid[i][j] = 0;
        } else if (grid[i][j] == 1 && neighbors == 2 && rand() % 2 == 0) {
          grid[i][j] = 1;
        } else {
          grid[i][j] = 0;
        }
      }
    }

    // Print the current grid
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }

    // Increment the generation
    generation++;
  }
}

int main() {
  int grid[GRID_SIZE][GRID_SIZE];
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  life(grid, 0);

  return 0;
}