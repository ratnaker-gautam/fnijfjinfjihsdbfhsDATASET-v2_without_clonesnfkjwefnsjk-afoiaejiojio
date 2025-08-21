//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 9

// Function to check if a number is safe to place in a cell
bool is_safe(int grid[BOARD_SIZE][BOARD_SIZE], int row, int col, int num) {
  // Check row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (grid[row][i] == num) {
      return false;
    }
  }

  // Check column
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (grid[i][col] == num) {
      return false;
    }
  }

  // Check 3x3 box
  int box_row = row / 3 * 3;
  int box_col = col / 3 * 3;
  for (int i = box_row; i < box_row + 3; i++) {
    for (int j = box_col; j < box_col + 3; j++) {
      if (grid[i][j] == num) {
        return false;
      }
    }
  }

  // If all checks pass, the number is safe to place
  return true;
}

// Function to solve the Sudoku puzzle using backtracking
bool solve_sudoku(int grid[BOARD_SIZE][BOARD_SIZE]) {
  // Find an empty cell
  int row, col;
  for (row = 0; row < BOARD_SIZE; row++) {
    for (col = 0; col < BOARD_SIZE; col++) {
      if (grid[row][col] == 0) {
        goto found;
      }
    }
  }

  // If no empty cell found, the puzzle is solved
  return true;

found:

  // Try all possible numbers for the empty cell
  for (int num = 1; num <= BOARD_SIZE; num++) {
    // Check if the number is safe to place
    if (is_safe(grid, row, col, num)) {
      // Place the number in the cell
      grid[row][col] = num;

      // Recursively solve the rest of the puzzle
      if (solve_sudoku(grid)) {
        return true;
      }

      // If the recursive call fails, reset the cell to empty
      grid[row][col] = 0;
    }
  }

  // If no safe number found, backtrack
  return false;
}

// Function to print the Sudoku puzzle
void print_sudoku(int grid[BOARD_SIZE][BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the Sudoku puzzle
  int grid[BOARD_SIZE][BOARD_SIZE] = {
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

  // Solve the Sudoku puzzle
  if (solve_sudoku(grid)) {
    printf("The solved Sudoku puzzle is:\n");
    print_sudoku(grid);
  } else {
    printf("The puzzle is unsolvable.\n");
  }

  return 0;
}