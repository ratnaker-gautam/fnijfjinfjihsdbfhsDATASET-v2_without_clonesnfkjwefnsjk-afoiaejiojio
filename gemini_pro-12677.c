//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the Sudoku board
#define SIZE 9

// Define the possible values for each cell
#define POSSIBLE_VALUES 9

// Create a structure to represent a Sudoku cell
typedef struct {
  int value;
  bool possible[POSSIBLE_VALUES];
} Cell;

// Create a structure to represent a Sudoku board
typedef struct {
  Cell cells[SIZE][SIZE];
} Board;

// Function to initialize a Sudoku board
void init_board(Board *board) {
  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      board->cells[row][col].value = 0;
      for (int i = 0; i < POSSIBLE_VALUES; i++) {
        board->cells[row][col].possible[i] = true;
      }
    }
  }
}

// Function to print a Sudoku board
void print_board(Board *board) {
  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      printf("%d ", board->cells[row][col].value);
    }
    printf("\n");
  }
}

// Function to check if a Sudoku board is valid
bool is_valid_board(Board *board) {
  // Check for duplicate values in each row
  for (int row = 0; row < SIZE; row++) {
    bool values[POSSIBLE_VALUES] = {false};
    for (int col = 0; col < SIZE; col++) {
      if (board->cells[row][col].value != 0 && values[board->cells[row][col].value - 1] == true) {
        return false;
      }
      values[board->cells[row][col].value - 1] = true;
    }
  }

  // Check for duplicate values in each column
  for (int col = 0; col < SIZE; col++) {
    bool values[POSSIBLE_VALUES] = {false};
    for (int row = 0; row < SIZE; row++) {
      if (board->cells[row][col].value != 0 && values[board->cells[row][col].value - 1] == true) {
        return false;
      }
      values[board->cells[row][col].value - 1] = true;
    }
  }

  // Check for duplicate values in each 3x3 sub-grid
  for (int row = 0; row < SIZE; row += 3) {
    for (int col = 0; col < SIZE; col += 3) {
      bool values[POSSIBLE_VALUES] = {false};
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          if (board->cells[row + i][col + j].value != 0 && values[board->cells[row + i][col + j].value - 1] == true) {
            return false;
          }
          values[board->cells[row + i][col + j].value - 1] = true;
        }
      }
    }
  }

  return true;
}

// Function to solve a Sudoku board using backtracking
bool solve_board(Board *board) {
  // Find the first empty cell
  int row, col;
  for (row = 0; row < SIZE; row++) {
    for (col = 0; col < SIZE; col++) {
      if (board->cells[row][col].value == 0) {
        goto found;
      }
    }
  }
  return true;  // No empty cells, the board is solved

found:
  // Try all possible values for the empty cell
  for (int value = 1; value <= POSSIBLE_VALUES; value++) {
    // Check if the value is valid for the cell
    if (is_valid_board(board)) {
      // Set the value for the cell
      board->cells[row][col].value = value;

      // Recursively solve the board with the new value
      if (solve_board(board)) {
        return true;  // The board was solved with the new value
      }

      // If the board was not solved with the new value, reset the cell to empty
      board->cells[row][col].value = 0;
    }
  }

  // No valid values could be found for the cell, backtrack
  return false;
}

int main() {
  // Create a Sudoku board
  Board board;
  init_board(&board);

  // Solve the Sudoku board
  if (solve_board(&board)) {
    // Print the solved Sudoku board
    print_board(&board);
  } else {
    printf("No solution found for the given Sudoku board.\n");
  }

  return 0;
}