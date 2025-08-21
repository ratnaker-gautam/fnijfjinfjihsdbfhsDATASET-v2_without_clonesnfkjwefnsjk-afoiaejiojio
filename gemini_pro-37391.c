//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// The sudoku puzzle to be solved
int puzzle[9][9] = {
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

// Function to check if a number is safe to place in a cell
int isSafe(int row, int col, int num) {
  // Check the row
  for (int i = 0; i < 9; i++) {
    if (puzzle[row][i] == num) {
      return 0;
    }
  }

  // Check the column
  for (int i = 0; i < 9; i++) {
    if (puzzle[i][col] == num) {
      return 0;
    }
  }

  // Check the box
  int boxRow = row / 3;
  int boxCol = col / 3;
  for (int i = 3 * boxRow; i < 3 * boxRow + 3; i++) {
    for (int j = 3 * boxCol; j < 3 * boxCol + 3; j++) {
      if (puzzle[i][j] == num) {
        return 0;
      }
    }
  }

  // If the number is safe to place, return true
  return 1;
}

// Function to solve the sudoku puzzle
int solveSudoku() {
  // Iterate over all the cells in the puzzle
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      // If the cell is empty, try to place a number in it
      if (puzzle[row][col] == 0) {
        // Try all possible numbers
        for (int num = 1; num <= 9; num++) {
          // If the number is safe to place, place it in the cell
          if (isSafe(row, col, num)) {
            puzzle[row][col] = num;

            // Recursively solve the rest of the puzzle
            if (solveSudoku()) {
              return 1;
            } else {
              // If the rest of the puzzle cannot be solved, reset the cell to empty
              puzzle[row][col] = 0;
            }
          }
        }

        // If no number can be placed in the cell, the puzzle cannot be solved
        return 0;
      }
    }
  }

  // If all the cells have been filled, the puzzle has been solved
  return 1;
}

// Function to print the solved sudoku puzzle
void printSudoku() {
  // Iterate over all the cells in the puzzle
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      // Print the number in the cell
      printf("%d ", puzzle[row][col]);
    }
    printf("\n");
  }
}

int main() {
  // Solve the sudoku puzzle
  if (solveSudoku()) {
    // Print the solved puzzle
    printSudoku();
  } else {
    // The puzzle cannot be solved
    printf("The puzzle cannot be solved.\n");
  }

  return 0;
}