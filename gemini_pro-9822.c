//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

// Function to print the Sudoku puzzle
void printPuzzle(int puzzle[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", puzzle[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a number is safe to place in a given cell
int isSafe(int puzzle[SIZE][SIZE], int row, int col, int num) {
  // Check the row
  for (int i = 0; i < SIZE; i++) {
    if (puzzle[row][i] == num) {
      return 0;
    }
  }

  // Check the column
  for (int i = 0; i < SIZE; i++) {
    if (puzzle[i][col] == num) {
      return 0;
    }
  }

  // Check the box
  int boxRow = row / 3;
  int boxCol = col / 3;
  for (int i = boxRow * 3; i < (boxRow + 1) * 3; i++) {
    for (int j = boxCol * 3; j < (boxCol + 1) * 3; j++) {
      if (puzzle[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}

// Function to solve the Sudoku puzzle using recursion
int solvePuzzle(int puzzle[SIZE][SIZE]) {
  // Find the first empty cell
  int row, col;
  for (row = 0; row < SIZE; row++) {
    for (col = 0; col < SIZE; col++) {
      if (puzzle[row][col] == 0) {
        goto found;
      }
    }
  }
  return 1;

found:

  // Try all possible numbers for the empty cell
  for (int num = 1; num <= SIZE; num++) {
    // Check if the number is safe to place in the cell
    if (isSafe(puzzle, row, col, num)) {
      // Place the number in the cell
      puzzle[row][col] = num;

      // Solve the rest of the puzzle recursively
      if (solvePuzzle(puzzle)) {
        return 1;
      } else {
        // If the puzzle cannot be solved, reset the cell to 0
        puzzle[row][col] = 0;
      }
    }
  }

  return 0;
}

int main() {
  // Initialize the Sudoku puzzle
  int puzzle[SIZE][SIZE] = {
      {5, 3, 0, 0, 7, 0, 0, 0, 0},
      {6, 0, 0, 1, 9, 5, 0, 0, 0},
      {0, 9, 8, 0, 0, 0, 0, 6, 0},
      {8, 0, 0, 0, 6, 0, 0, 0, 3},
      {4, 0, 0, 8, 0, 3, 0, 0, 1},
      {7, 0, 0, 0, 2, 0, 0, 0, 6},
      {0, 6, 0, 0, 0, 0, 2, 8, 0},
      {0, 0, 0, 4, 1, 9, 0, 0, 5},
      {0, 0, 0, 0, 8, 0, 0, 7, 9}};

  // Print the unsolved puzzle
  printf("Unsolved Puzzle:\n");
  printPuzzle(puzzle);

  // Solve the puzzle
  if (solvePuzzle(puzzle)) {
    // Print the solved puzzle
    printf("Solved Puzzle:\n");
    printPuzzle(puzzle);
  } else {
    printf("Puzzle could not be solved\n");
  }

  return 0;
}