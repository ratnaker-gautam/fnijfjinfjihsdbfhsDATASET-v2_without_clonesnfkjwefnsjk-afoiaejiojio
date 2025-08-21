//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Sudoku grid
int grid[9][9];

// Function to print the Sudoku grid
void print_grid() {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the given number is safe to put in the given cell
int is_safe(int row, int col, int num) {
  // Check the row
  for (int i = 0; i < 9; i++) {
    if (grid[row][i] == num) {
      return 0;
    }
  }

  // Check the column
  for (int j = 0; j < 9; j++) {
    if (grid[j][col] == num) {
      return 0;
    }
  }

  // Check the box
  int box_row_start = row - row % 3;
  int box_col_start = col - col % 3;

  for (int i = box_row_start; i < box_row_start + 3; i++) {
    for (int j = box_col_start; j < box_col_start + 3; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  // If all checks pass, return true
  return 1;
}

// Function to solve the Sudoku puzzle
int solve_sudoku() {
  // Loop through all the cells
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      // If the cell is empty, try to fill it
      if (grid[row][col] == 0) {
        // Try all possible numbers
        for (int num = 1; num <= 9; num++) {
          // If the number is safe to put in the cell, put it there and continue solving
          if (is_safe(row, col, num)) {
            grid[row][col] = num;
            if (solve_sudoku()) {
              return 1;
            } else {
              // If the number doesn't lead to a solution, reset the cell and try the next number
              grid[row][col] = 0;
            }
          }
        }
        // If no number leads to a solution, return false
        return 0;
      }
    }
  }

  // If all cells are filled, the puzzle is solved
  return 1;
}

// Main function
int main() {
  // Initialize the Sudoku grid
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      grid[i][j] = 0;
    }
  }

  // Read the Sudoku puzzle from the user
  printf("Enter the Sudoku puzzle (0 for empty cells):\n");
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      scanf("%d", &grid[i][j]);
    }
  }

  // Print the original Sudoku puzzle
  printf("Original Sudoku puzzle:\n");
  print_grid();

  // Solve the Sudoku puzzle
  if (solve_sudoku()) {
    // Print the solved Sudoku puzzle
    printf("Solved Sudoku puzzle:\n");
    print_grid();
  } else {
    printf("The Sudoku puzzle could not be solved.\n");
  }

  return 0;
}