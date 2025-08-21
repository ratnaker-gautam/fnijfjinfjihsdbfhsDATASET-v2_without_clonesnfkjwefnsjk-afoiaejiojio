//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

#define N 9

int main() {
  int grid[N][N];
  int solved = 0;

  // Initialize the grid with zeros
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }

  // Solve the puzzle
  if (solve(grid)) {
    solved = 1;
  }

  // Print the solution
  if (solved) {
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("No solution found.\n");
  }

  return 0;
}

int solve(int grid[N][N]) {
  // Find an empty cell
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        // Try all possible values for the cell
        for (int k = 1; k <= N; k++) {
          // If the value is valid, set it and recursively solve the puzzle
          if (is_valid(grid, i, j, k)) {
            grid[i][j] = k;
            if (solve(grid)) {
              return 1;
            }
          }
        }

        // If no valid value was found, reset the cell to zero and return false
        grid[i][j] = 0;
        return 0;
      }
    }
  }

  // If all cells are filled, the puzzle is solved
  return 1;
}

int is_valid(int grid[N][N], int row, int col, int val) {
  // Check if the value is already in the row
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == val) {
      return 0;
    }
  }

  // Check if the value is already in the column
  for (int i = 0; i < N; i++) {
    if (grid[i][col] == val) {
      return 0;
    }
  }

  // Check if the value is already in the 3x3 box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (grid[i][j] == val) {
        return 0;
      }
    }
  }

  // If the value is not in the row, column, or box, it is valid
  return 1;
}