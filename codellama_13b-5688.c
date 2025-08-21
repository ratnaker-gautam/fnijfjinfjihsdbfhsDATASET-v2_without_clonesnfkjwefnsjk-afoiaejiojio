//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: active
/*
 * C Program to solve a Sudoku puzzle using backtracking
 */

#include <stdio.h>

// Function to print the Sudoku puzzle
void print_sudoku(int sudoku[9][9]) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", sudoku[i][j]);
      if (j == 2 || j == 5) {
        printf(" | ");
      }
    }
    printf("\n");
    if (i == 2 || i == 5) {
      printf("------------------------------------\n");
    }
  }
  printf("\n");
}

// Function to check if a number can be placed in a cell
int is_safe(int sudoku[9][9], int row, int col, int num) {
  // Check if the number is already present in the row
  for (int i = 0; i < 9; i++) {
    if (sudoku[row][i] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the column
  for (int i = 0; i < 9; i++) {
    if (sudoku[i][col] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the 3x3 sub-grid
  int row_start = (row / 3) * 3;
  int col_start = (col / 3) * 3;
  for (int i = row_start; i < row_start + 3; i++) {
    for (int j = col_start; j < col_start + 3; j++) {
      if (sudoku[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}

// Function to solve the Sudoku puzzle using backtracking
void solve_sudoku(int sudoku[9][9]) {
  // Find an unassigned location
  int row = 0;
  int col = 0;
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (sudoku[i][j] == 0) {
        row = i;
        col = j;
        break;
      }
    }
  }

  // Check if the Sudoku is solved
  if (row == 9 && col == 9) {
    print_sudoku(sudoku);
    return;
  }

  // Try all possible numbers in the location
  for (int num = 1; num <= 9; num++) {
    if (is_safe(sudoku, row, col, num)) {
      sudoku[row][col] = num;
      solve_sudoku(sudoku);
      sudoku[row][col] = 0;
    }
  }
}

int main() {
  int sudoku[9][9] = {
    {3, 0, 6, 5, 0, 8, 4, 0, 0},
    {5, 2, 0, 0, 0, 0, 0, 0, 0},
    {0, 8, 7, 0, 0, 0, 0, 3, 1},
    {0, 0, 3, 0, 1, 0, 0, 8, 0},
    {9, 0, 0, 8, 6, 3, 0, 0, 5},
    {0, 5, 0, 0, 9, 0, 6, 0, 0},
    {1, 3, 0, 0, 0, 0, 2, 5, 0},
    {0, 0, 0, 0, 0, 0, 0, 7, 4},
    {0, 0, 5, 2, 0, 6, 3, 0, 0}
  };

  solve_sudoku(sudoku);

  return 0;
}