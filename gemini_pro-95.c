//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 9

bool is_safe(int grid[N][N], int row, int col, int num) {
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num || grid[i][col] == num) {
      return false;
    }
  }

  int box_row_start = row - row % 3;
  int box_col_start = col - col % 3;

  for (int i = box_row_start; i < box_row_start + 3; i++) {
    for (int j = box_col_start; j < box_col_start + 3; j++) {
      if (grid[i][j] == num) {
        return false;
      }
    }
  }

  return true;
}

bool solve_sudoku(int grid[N][N]) {
  for (int row = 0; row < N; row++) {
    for (int col = 0; col < N; col++) {
      if (grid[row][col] == 0) {
        for (int num = 1; num <= N; num++) {
          if (is_safe(grid, row, col, num)) {
            grid[row][col] = num;

            if (solve_sudoku(grid)) {
              return true;
            } else {
              grid[row][col] = 0;
            }
          }
        }

        return false;
      }
    }
  }

  return true;
}

void print_sudoku(int grid[N][N]) {
  for (int row = 0; row < N; row++) {
    for (int col = 0; col < N; col++) {
      printf("%d ", grid[row][col]);
    }
    printf("\n");
  }
}

int main() {
  int grid[N][N] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
  };

  if (solve_sudoku(grid)) {
    print_sudoku(grid);
  } else {
    printf("No solution exists\n");
  }

  return 0;
}