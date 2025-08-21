//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create a 2D grid of cells
  int grid[GRID_SIZE][GRID_SIZE];

  // Initialize all cells to be closed
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Open some cells randomly
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand() % 100 < 50) {
        grid[i][j] = 1;
      }
    }
  }

  // Print the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Check if the grid percolates
  int percolates = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[i][0] == 1) {
      percolates = 1;
      break;
    }
  }

  // Print the result
  if (percolates) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}