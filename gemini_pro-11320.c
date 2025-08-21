//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

#define N 9

int grid[N][N];

int main() {
  int i, j, k, l, m, n;
  int count = 0;

  // Initialize the grid with zeros
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }

  // Read the grid from the input
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      scanf("%d", &grid[i][j]);
    }
  }

  // Solve the grid
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        // Find the possible values for the cell
        int possible[N];
        for (k = 0; k < N; k++) {
          possible[k] = 1;
        }
        for (k = 0; k < N; k++) {
          if (grid[i][k] != 0) {
            possible[grid[i][k] - 1] = 0;
          }
        }
        for (k = 0; k < N; k++) {
          if (grid[k][j] != 0) {
            possible[grid[k][j] - 1] = 0;
          }
        }
        for (k = 0; k < N; k++) {
          for (l = 0; l < N; l++) {
            if (grid[k][l] != 0) {
              possible[grid[k][l] - 1] = 0;
            }
          }
        }

        // Count the number of possible values
        count = 0;
        for (k = 0; k < N; k++) {
          if (possible[k] == 1) {
            count++;
          }
        }

        // If there is only one possible value, assign it to the cell
        if (count == 1) {
          for (k = 0; k < N; k++) {
            if (possible[k] == 1) {
              grid[i][j] = k + 1;
              break;
            }
          }
        }
      }
    }
  }

  // Print the solved grid
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}