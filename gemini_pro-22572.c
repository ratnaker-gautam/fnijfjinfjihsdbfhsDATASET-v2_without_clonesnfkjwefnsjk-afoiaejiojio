//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define BOARD_SIZE 9
#define BOARD_COLUMNS 9
#define BOARD_ROWS 9

// A 2D array to represent the Sudoku board
int board[BOARD_ROWS][BOARD_COLUMNS] = {
{0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0},

{0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0},

{0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0}};

// A function to print the Sudoku board
void print_board() {
  for (int i = 0; i < BOARD_ROWS; i++) {
    for (int j = 0; j < BOARD_COLUMNS; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// A function to check if a value is valid in a given position
int is_valid(int row, int col, int value) {
  // Check if the value is already present in the row
  for (int i = 0; i < BOARD_COLUMNS; i++) {
    if (board[row][i] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column
  for (int i = 0; i < BOARD_ROWS; i++) {
    if (board[i][col] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 sub-grid
  int box_row = row - row % 3;
  int box_col = col - col % 3;
  for (int i = box_row; i < box_row + 3; i++) {
    for (int j = box_col; j < box_col + 3; j++) {
      if (board[i][j] == value) {
        return 0;
      }
    }
  }

  // If none of the above conditions are met, the value is valid
  return 1;
}

// A function to solve the Sudoku puzzle
int solve_sudoku() {
  // Loop through all the cells in the board
  for (int row = 0; row < BOARD_ROWS; row++) {
    for (int col = 0; col < BOARD_COLUMNS; col++) {
      // If the cell is empty, try to fill it with a valid value
      if (board[row][col] == 0) {
        for (int value = 1; value <= BOARD_SIZE; value++) {
          // Check if the value is valid in the given position
          if (is_valid(row, col, value)) {
            // Set the cell to the valid value
            board[row][col] = value;

            // Recursively call the solve_sudoku function to fill the remaining cells
            if (solve_sudoku()) {
              // If the puzzle is solved, return true
              return 1;
            } else {
              // If the puzzle is not solved, reset the cell to 0
              board[row][col] = 0;
            }
          }
        }

        // If no valid value is found for the cell, the puzzle is not solvable
        return 0;
      }
    }
  }

  // If the loop completes without returning false, the puzzle is solved
  return 1;
}

// A main function to test the Sudoku solver
int main() {
  // Print the initial Sudoku board
  printf("Initial Sudoku board:\n");
  print_board();

  // Solve the Sudoku puzzle
  if (solve_sudoku()) {
    // Print the solved Sudoku board
    printf("Solved Sudoku board:\n");
    print_board();
  } else {
    // Print an error message if the puzzle is not solvable
    printf("The Sudoku puzzle is not solvable.\n");
  }

  return 0;
}