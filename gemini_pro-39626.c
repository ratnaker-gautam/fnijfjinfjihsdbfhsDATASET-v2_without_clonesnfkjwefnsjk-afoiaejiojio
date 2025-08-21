//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define N 100

int grid[N][N];

int main() {
  int i, j, k, count = 0;

  // Initialize the grid to 0
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }

  // Open a random number generator
  srand(time(NULL));

  // Iterate over the grid and randomly open cells
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (rand() % 2 == 0) {
        grid[i][j] = 1;
      }
    }
  }

  // Check for percolation
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 1) {
        // Check if there is a path to the bottom of the grid
        for (k = i; k < N; k++) {
          if (grid[k][j] == 0) {
            break;
          }
        }
        if (k == N) {
          count++;
        }
      }
    }
  }

  // Print the number of percolating paths
  printf("Number of percolating paths: %d\n", count);

  return 0;
}