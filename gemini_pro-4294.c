//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Sudoku board
int board[9][9];

// Function to check if a number is safe to place in a cell
int isSafe(int row, int col, int num) {
  // Check row
  for (int i = 0; i < 9; i++) {
    if (board[row][i] == num) {
      return 0;
    }
  }

  // Check column
  for (int i = 0; i < 9; i++) {
    if (board[i][col] == num) {
      return 0;
    }
  }

  // Check 3x3 box
  int boxRow = row / 3;
  int boxCol = col / 3;
  for (int i = boxRow * 3; i < boxRow * 3 + 3; i++) {
    for (int j = boxCol * 3; j < boxCol * 3 + 3; j++) {
      if (board[i][j] == num) {
        return 0;
      }
    }
  }

  // If all checks pass, return 1
  return 1;
}

// Function to solve the Sudoku puzzle
int solveSudoku() {
  // Loop through all cells
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      // If the cell is empty, try to place a number in it
      if (board[row][col] == 0) {
        // Loop through all possible numbers
        for (int num = 1; num <= 9; num++) {
          // If the number is safe to place, place it in the cell
          if (isSafe(row, col, num)) {
            board[row][col] = num;

            // Recursively solve the rest of the puzzle
            if (solveSudoku()) {
              return 1;
            }

            // If the recursive call fails, reset the cell to 0
            board[row][col] = 0;
          }
        }

        // If no safe number could be placed in the cell, return 0
        return 0;
      }
    }
  }

  // If all cells have been filled, the puzzle is solved
  return 1;
}

// Function to print the Sudoku puzzle
void printSudoku() {
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      printf("%d ", board[row][col]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the Sudoku board
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      board[i][j] = 0;
    }
  }

  // Solve the Sudoku puzzle
  if (solveSudoku()) {
    // Print the solved puzzle
    printSudoku();
  } else {
    // The puzzle could not be solved
    printf("No solution found\n");
  }

  return 0;
}