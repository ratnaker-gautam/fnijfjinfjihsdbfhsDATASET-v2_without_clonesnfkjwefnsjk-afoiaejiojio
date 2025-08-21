//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the Sudoku board
#define BOARD_SIZE 9

// Define the possible values for a cell
#define POSSIBLE_VALUES 9

// Define the data type for a Sudoku board
typedef int SudokuBoard[BOARD_SIZE][BOARD_SIZE];

// Define the data type for a list of possible values
typedef int PossibleValues[POSSIBLE_VALUES];

// Function to print the Sudoku board
void print_board(SudokuBoard board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a value is possible for a cell
bool is_possible(SudokuBoard board, int row, int col, int value) {
  // Check if the value is already in the row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[row][i] == value) {
      return false;
    }
  }

  // Check if the value is already in the column
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][col] == value) {
      return false;
    }
  }

  // Check if the value is already in the 3x3 box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (board[i][j] == value) {
        return false;
      }
    }
  }

  // If the value is not in the row, column, or 3x3 box, then it is possible
  return true;
}

// Function to find the possible values for a cell
void find_possible_values(SudokuBoard board, int row, int col, PossibleValues possible_values) {
  // Initialize the list of possible values to all possible values
  for (int i = 0; i < POSSIBLE_VALUES; i++) {
    possible_values[i] = i + 1;
  }

  // Iterate over the row, column, and 3x3 box to remove impossible values
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[row][i] != 0) {
      possible_values[board[row][i] - 1] = 0;
    }
    if (board[i][col] != 0) {
      possible_values[board[i][col] - 1] = 0;
    }
  }

  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (board[i][j] != 0) {
        possible_values[board[i][j] - 1] = 0;
      }
    }
  }
}

// Function to solve the Sudoku board
bool solve_sudoku(SudokuBoard board) {
  // Iterate over the cells in the board
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      // If the cell is empty, then find the possible values for it
      if (board[row][col] == 0) {
        PossibleValues possible_values;
        find_possible_values(board, row, col, possible_values);

        // Iterate over the possible values for the cell
        for (int i = 0; i < POSSIBLE_VALUES; i++) {
          // If the value is possible, then set it and recursively solve the board
          if (possible_values[i] != 0) {
            board[row][col] = possible_values[i];
            if (solve_sudoku(board)) {
              return true;
            }
            // If the recursive call failed, then reset the cell to 0
            board[row][col] = 0;
          }
        }

        // If no possible values were found, then the board is unsolvable
        return false;
      }
    }
  }

  // If all the cells were filled, then the board is solved
  return true;
}

// Main function
int main() {
  // Create a Sudoku board
  SudokuBoard board = {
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

  // Solve the Sudoku board
  if (solve_sudoku(board)) {
    // Print the solved board
    print_board(board);
  } else {
    // The board is unsolvable
    printf("The board is unsolvable.\n");
  }

  return 0;
}