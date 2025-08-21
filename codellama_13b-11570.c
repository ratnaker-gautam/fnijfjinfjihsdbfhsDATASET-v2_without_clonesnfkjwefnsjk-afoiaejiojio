//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
// Percolation Simulator in C
  // Written by [Your Name]

  #include <stdio.h>
  #include <stdlib.h>
  #include <time.h>

  #define N 100
  #define T 100000

  int main() {
      // Initialize random number generator
      srand(time(NULL));

      // Initialize grid
      int grid[N][N];
      for (int i = 0; i < N; i++) {
          for (int j = 0; j < N; j++) {
              grid[i][j] = 0;
          }
      }

      // Simulate percolation
      int num_percolated = 0;
      for (int t = 0; t < T; t++) {
          // Pick a random site
          int i = rand() % N;
          int j = rand() % N;

          // Check if site is already occupied
          if (grid[i][j] == 1) {
              continue;
          }

          // Flip the site
          grid[i][j] = 1;

          // Check if the system percolates
          if (percolates(grid, N)) {
              num_percolated++;
          }
      }

      // Print results
      printf("Percolation probability: %f\n", (double) num_percolated / T);

      return 0;
  }

  // Check if the system percolates
  int percolates(int grid[N][N], int n) {
      // Check if the top row is percolated
      for (int j = 0; j < n; j++) {
          if (grid[0][j] == 1) {
              return 1;
          }
      }

      // Check if the bottom row is percolated
      for (int j = 0; j < n; j++) {
          if (grid[n - 1][j] == 1) {
              return 1;
          }
      }

      // Check if there is a path from the top to the bottom
      for (int i = 1; i < n - 1; i++) {
          for (int j = 0; j < n; j++) {
              if (grid[i][j] == 1 && grid[i + 1][j] == 1) {
                  return 1;
              }
          }
      }

      return 0;
  }