//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: future-proof
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9
#define BOX_SIZE 3

// Function to print the sudoku puzzle
void print_puzzle(int puzzle[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", puzzle[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a number is safe to place in a cell
bool is_safe(int puzzle[SIZE][SIZE], int row, int col, int num) {
  // Check row
  for (int i = 0; i < SIZE; i++) {
    if (puzzle[row][i] == num) {
      return false;
    }
  }

  // Check column
  for (int i = 0; i < SIZE; i++) {
    if (puzzle[i][col] == num) {
      return false;
    }
  }

  // Check box
  int box_row = row / BOX_SIZE;
  int box_col = col / BOX_SIZE;
  for (int i = box_row * BOX_SIZE; i < (box_row + 1) * BOX_SIZE; i++) {
    for (int j = box_col * BOX_SIZE; j < (box_col + 1) * BOX_SIZE; j++) {
      if (puzzle[i][j] == num) {
        return false;
      }
    }
  }

  return true;
}

// Function to solve the sudoku puzzle
bool solve_sudoku(int puzzle[SIZE][SIZE]) {
  // Find an empty cell
  int row, col;
  bool found = false;
  for (row = 0; row < SIZE; row++) {
    for (col = 0; col < SIZE; col++) {
      if (puzzle[row][col] == 0) {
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

  // Try all possible values for the empty cell
  for (int num = 1; num <= SIZE; num++) {
    // If the number is safe to place
    if (is_safe(puzzle, row, col, num)) {
      // Place the number in the cell
      puzzle[row][col] = num;

      // Recursively solve the remaining puzzle
      if (solve_sudoku(puzzle)) {
        return true;
      }

      // If the puzzle couldn't be solved with the current number, reset the cell to empty
      puzzle[row][col] = 0;
    }
  }

  // If none of the possible values worked, the puzzle cannot be solved
  return false;
}

int main() {
  // Create a sudoku puzzle
  int puzzle[SIZE][SIZE] = {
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

  // Solve the puzzle
  if (solve_sudoku(puzzle)) {
    // Print the solved puzzle
    print_puzzle(puzzle);
  } else {
    printf("The puzzle could not be solved.\n");
  }

  return 0;
}