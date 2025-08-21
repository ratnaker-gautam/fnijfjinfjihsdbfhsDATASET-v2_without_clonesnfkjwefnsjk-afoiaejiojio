//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 9

// Function to print the Sudoku puzzle
void print_sudoku(int grid[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a number is safe to be placed in a cell
int is_safe(int grid[SIZE][SIZE], int row, int col, int num) {
  // Check row
  for (int i = 0; i < SIZE; i++) {
    if (grid[row][i] == num) {
      return 0;
    }
  }

  // Check column
  for (int i = 0; i < SIZE; i++) {
    if (grid[i][col] == num) {
      return 0;
    }
  }

  // Check 3x3 box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}

// Function to solve the Sudoku puzzle
int solve_sudoku(int grid[SIZE][SIZE]) {
  // Find an empty cell
  int row, col;
  for (row = 0; row < SIZE; row++) {
    for (col = 0; col < SIZE; col++) {
      if (grid[row][col] == 0) {
        goto found;
      }
    }
  }

  // If there are no empty cells, the puzzle is solved
  return 1;

found:
  // Try all possible numbers for the empty cell
  for (int num = 1; num <= SIZE; num++) {
    // If the number is safe to be placed in the cell
    if (is_safe(grid, row, col, num)) {
      // Place the number in the cell
      grid[row][col] = num;

      // Recursively solve the puzzle
      if (solve_sudoku(grid)) {
        return 1;
      }

      // If the puzzle is not solved, reset the cell to 0
      grid[row][col] = 0;
    }
  }

  // If no number is safe to be placed in the cell, the puzzle is not solvable
  return 0;
}

int main() {
  // Create a Sudoku puzzle
  int grid[SIZE][SIZE] = {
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

  // Solve the puzzle
  if (solve_sudoku(grid)) {
    // Print the solved puzzle
    print_sudoku(grid);
  } else {
    printf("The puzzle is not solvable.\n");
  }

  return 0;
}