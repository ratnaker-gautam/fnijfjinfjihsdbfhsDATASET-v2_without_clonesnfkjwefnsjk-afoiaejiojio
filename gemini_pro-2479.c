//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define P_THRESH 0.5

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create grid
  int grid[GRID_SIZE][GRID_SIZE];

  // Initialize grid to 0s
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Open sites with probability P_THRESH
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if ((double)rand() / RAND_MAX < P_THRESH) {
        grid[i][j] = 1;
      }
    }
  }

  // Print grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Check for percolation
  int percolates = 0;

  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[i][0] == 1) {
      // Check if there is a path to the bottom
      int j = 0;
      while (j < GRID_SIZE && grid[i][j] == 1) {
        j++;
      }
      if (j == GRID_SIZE) {
        percolates = 1;
        break;
      }
    }
  }

  if (percolates) {
    printf("Grid percolates!\n");
  } else {
    printf("Grid does not percolate.\n");
  }

  return 0;
}