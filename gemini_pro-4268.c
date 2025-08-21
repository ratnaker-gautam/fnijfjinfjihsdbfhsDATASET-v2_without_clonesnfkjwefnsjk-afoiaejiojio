//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define N 10

int main() {
  // Define the grid
  int grid[N][N];

  // Initialize the grid to all closed
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }

  // Open some random cells
  srand(time(NULL));
  for (int i = 0; i < N * N / 2; i++) {
    int x = rand() % N;
    int y = rand() % N;
    grid[x][y] = 1;
  }

  // Print the grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Check for percolation
  int percolates = 0;
  for (int i = 0; i < N; i++) {
    if (grid[i][0] == 1) {
      percolates = 1;
      break;
    }
  }

  if (percolates) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}