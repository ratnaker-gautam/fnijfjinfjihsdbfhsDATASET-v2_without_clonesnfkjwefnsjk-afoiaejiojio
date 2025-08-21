//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9

int main() {
  int grid[N][N];
  int row[N][N+1];
  int col[N][N+1];
  int box[N][N+1];
  int i, j, k, l, m, n, o, p, q, r, s, t;
  int x, y, z, a, b, c, d, e, f, g, h, ii, jj;
  int solved = 0;

  // Initialize the grid
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = 0;
      row[i][j] = 0;
      col[i][j] = 0;
      box[i][j] = 0;
    }
  }

  // Read the grid from the input
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      scanf("%d", &grid[i][j]);
      if (grid[i][j] != 0) {
        row[i][grid[i][j]] = 1;
        col[j][grid[i][j]] = 1;
        box[(i/3)*3+(j/3)][grid[i][j]] = 1;
      }
    }
  }

  // Solve the grid
  while (!solved) {
    // Find an empty cell
    for (i = 0; i < N; i++) {
      for (j = 0; j < N; j++) {
        if (grid[i][j] == 0) {
          goto found;
        }
      }
    }

    // No empty cells found, the grid is solved
    solved = 1;
    break;

  found:

    // Find the possible values for the empty cell
    for (k = 1; k <= N; k++) {
      if (row[i][k] == 0 && col[j][k] == 0 && box[(i/3)*3+(j/3)][k] == 0) {
        grid[i][j] = k;
        row[i][k] = 1;
        col[j][k] = 1;
        box[(i/3)*3+(j/3)][k] = 1;

        // Recursively solve the grid
        if (main() == 1) {
          return 1;
        }

        // If the recursive call failed, reset the cell to 0 and continue
        grid[i][j] = 0;
        row[i][k] = 0;
        col[j][k] = 0;
        box[(i/3)*3+(j/3)][k] = 0;
      }
    }

    // No possible values found, the grid is unsolvable
    return 0;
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