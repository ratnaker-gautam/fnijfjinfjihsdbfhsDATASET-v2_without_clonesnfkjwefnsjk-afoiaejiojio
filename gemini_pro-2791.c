//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int grid[N][N];

void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
    }
  }
}

int main() {
  srand(time(NULL));
  init_grid();

  // Simulate percolation by repeatedly opening cells until there is a path from the top to the bottom.
  int open_cells = 0;
  while (open_cells < N * N) {
    int i = rand() % N;
    int j = rand() % N;
    if (grid[i][j] == 0) {
      grid[i][j] = 1;
      open_cells++;

      // Check if there is a path from the top to the bottom.
      int path = 0;
      for (int k = 0; k < N; k++) {
        if (grid[k][0] == 1) {
          path = 1;
          break;
        }
      }
      for (int k = 0; k < N; k++) {
        if (path && grid[k][N - 1] == 1) {
          printf("Percolation threshold: %f\n", (double)open_cells / (N * N));
          return 0;
        }
      }
    }
  }

  printf("No percolation threshold found.\n");
  return 0;
}