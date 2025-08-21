//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
#include <stdio.h>
#define SIZE 9

void PrintGrid(int grid[SIZE][SIZE]) {
  printf("-------------------------\n");
  for (int i = 0; i < SIZE; ++i) {
    printf("| ");
    for (int j = 0; j < SIZE; ++j) {
      printf("%d ", grid[i][j]);
    }
    printf("|\n");
  }
  printf("-------------------------\n");
}

int IsSafe(int grid[SIZE][SIZE], int row, int col, int num) {
  // Check row
  for (int i = 0; i < SIZE; ++i) {
    if (grid[row][i] == num) {
      return 0;
    }
  }
  // Check column
  for (int j = 0; j < SIZE; ++j) {
    if (grid[j][col] == num) {
      return 0;
    }
  }
  // Check box
  int boxRow = row - row % 3;
  int boxCol = col - col % 3;
  for (int i = boxRow; i < boxRow + 3; ++i) {
    for (int j = boxCol; j < boxCol + 3; ++j) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }
  return 1;
}

int SolveSudoku(int grid[SIZE][SIZE]) {
  int row, col;
  // Find an empty cell
  for (row = 0; row < SIZE; ++row) {
    for (col = 0; col < SIZE; ++col) {
      if (grid[row][col] == 0) {
        goto found;
      }
    }
  }
  return 1;  // No empty cells, sudoku solved

found:
  // Try all possible numbers
  for (int num = 1; num <= SIZE; ++num) {
    if (IsSafe(grid, row, col, num)) {
      grid[row][col] = num;
      if (SolveSudoku(grid)) {
        return 1;  // Sudoku solved
      }
      grid[row][col] = 0;  // Backtrack
    }
  }
  return 0;  // No solution found
}

int main() {
  // Sherlock's sudoku puzzle
  int grid[SIZE][SIZE] = {
    {0, 0, 7, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 5, 0, 0, 0, 8, 0},
    {0, 5, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 4, 0, 0, 0},
    {0, 0, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 2, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 5, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 8},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  if (SolveSudoku(grid)) {
    printf("Elementary, my dear Watson!\n");
    PrintGrid(grid);
  } else {
    printf("No solution found.");
  }
  return 0;
}