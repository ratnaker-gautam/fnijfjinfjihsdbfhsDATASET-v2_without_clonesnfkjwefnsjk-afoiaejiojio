//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: authentic
/*
 * C Percolation Simulator
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Number of sites
#define T 1000 // Number of trials
#define P 0.5 // Probability of opening a site

int main() {
  int i, j, trial, opened;
  float percolation_prob;

  srand(time(NULL));

  // Initialize grid
  int grid[N][N];
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }

  // Run trials
  for (trial = 0; trial < T; trial++) {
    opened = 0;
    while (opened < N * N) {
      i = rand() % N;
      j = rand() % N;
      if (grid[i][j] == 0 && rand() < P) {
        grid[i][j] = 1;
        opened++;
      }
    }

    // Check for percolation
    if (isPercolated(grid)) {
      percolation_prob++;
    }
  }

  // Print results
  printf("Percolation probability: %f\n", percolation_prob / T);

  return 0;
}

int isPercolated(int grid[N][N]) {
  int i, j, percolated;

  // Check for percolation
  for (i = 0; i < N; i++) {
    if (grid[i][0] == 1 || grid[i][N - 1] == 1) {
      percolated = 1;
      break;
    }
  }

  for (j = 0; j < N; j++) {
    if (grid[0][j] == 1 || grid[N - 1][j] == 1) {
      percolated = 1;
      break;
    }
  }

  return percolated;
}