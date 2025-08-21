//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Grid dimensions
#define N 9

// Check if a number is safe to be placed in a cell
int isSafe(int grid[N][N], int row, int col, int num) {
  // Check row and column for the number
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num || grid[i][col] == num) {
      return 0;
    }
  }

  // Check the 3x3 subgrid
  int boxRowStart = row - row % 3;
  int boxColStart = col - col % 3;
  for (int i = boxRowStart; i < boxRowStart + 3; i++) {
    for (int j = boxColStart; j < boxColStart + 3; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  // If all checks pass, the number is safe to place
  return 1;
}

// Solve the Sudoku puzzle
int solveSudoku(int grid[N][N]) {
  // Find an empty cell
  int row, col;
  for (row = 0; row < N; row++) {
    for (col = 0; col < N; col++) {
      if (grid[row][col] == 0) {
        goto found;
      }
    }
  }
  return 1; // The grid is already solved

found:
  // Try all possible numbers for the empty cell
  for (int num = 1; num <= N; num++) {
    // If the number is safe to place
    if (isSafe(grid, row, col, num)) {
      // Place the number in the cell
      grid[row][col] = num;

      // Recursively solve the rest of the puzzle
      if (solveSudoku(grid)) {
        return 1; // The solution is found
      }

      // If the solution is not found, backtrack and try the next number
      grid[row][col] = 0;
    }
  }

  // If no solution is found, return false
  return 0;
}

// Print the Sudoku grid
void printSudoku(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // The Sudoku puzzle to be solved
  int grid[N][N] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}};

  // Solve the Sudoku puzzle
  if (solveSudoku(grid)) {
    printf("The solution is:\n");
    printSudoku(grid);
  } else {
    printf("No solution exists.\n");
  }

  return 0;
}