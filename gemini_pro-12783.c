//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Board size
#define N 9

// Function to check if a number is safe to place in a cell
bool isSafe(int grid[N][N], int row, int col, int num) {
  // Check row
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num) {
      return false;
    }
  }

  // Check column
  for (int j = 0; j < N; j++) {
    if (grid[j][col] == num) {
      return false;
    }
  }

  // Check box
  int boxRowStart = row - row % 3;
  int boxColStart = col - col % 3;
  for (int i = boxRowStart; i < boxRowStart + 3; i++) {
    for (int j = boxColStart; j < boxColStart + 3; j++) {
      if (grid[i][j] == num) {
        return false;
      }
    }
  }

  // If all checks pass, the number is safe to place
  return true;
}

// Function to solve the Sudoku puzzle
bool solveSudoku(int grid[N][N]) {
  // Find an empty cell
  int row, col;
  bool found = false;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        row = i;
        col = j;
        found = true;
        break;
      }
    }
    if (found) {
      break;
    }
  }

  // If no empty cell found, the puzzle is solved
  if (!found) {
    return true;
  }

  // Try all possible numbers for the empty cell
  for (int num = 1; num <= N; num++) {
    if (isSafe(grid, row, col, num)) {
      // Place the number in the cell
      grid[row][col] = num;

      // Recursively solve the puzzle
      if (solveSudoku(grid)) {
        return true;
      } else {
        // If the puzzle cannot be solved with the current number, reset the cell to 0
        grid[row][col] = 0;
      }
    }
  }

  // If no possible number can be placed in the empty cell, the puzzle cannot be solved
  return false;
}

// Function to print the Sudoku puzzle
void printSudoku(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the Sudoku puzzle
  int grid[N][N] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  // Solve the Sudoku puzzle
  if (solveSudoku(grid)) {
    // Print the solved puzzle
    printSudoku(grid);
  } else {
    printf("No solution found");
  }

  return 0;
}