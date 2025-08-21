//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: safe
// Sudoku solver in safe style

#include <stdio.h>

// Define the Sudoku board as a 2D array of integers
int board[9][9];

// Function to check if a value is valid in a given row
int valid_row(int row, int value) {
  for (int i = 0; i < 9; i++) {
    if (board[row][i] == value) return 0;
  }
  return 1;
}

// Function to check if a value is valid in a given column
int valid_column(int col, int value) {
  for (int i = 0; i < 9; i++) {
    if (board[i][col] == value) return 0;
  }
  return 1;
}

// Function to check if a value is valid in a given 3x3 block
int valid_block(int row, int col, int value) {
  int block_row = row - row % 3;
  int block_col = col - col % 3;
  for (int i = block_row; i < block_row + 3; i++) {
    for (int j = block_col; j < block_col + 3; j++) {
      if (board[i][j] == value) return 0;
    }
  }
  return 1;
}

// Function to check if a value is valid in a given position
int valid_position(int row, int col, int value) {
  return valid_row(row, value) && valid_column(col, value) && valid_block(row, col, value);
}

// Function to solve the Sudoku board recursively
int solve_sudoku() {
  // Find the first empty position
  int row, col;
  for (row = 0; row < 9; row++) {
    for (col = 0; col < 9; col++) {
      if (board[row][col] == 0) break;
    }
    if (col == 9) break;
  }
  if (row == 9) return 1; // The board is already solved

  // Try all possible values for the current position
  for (int value = 1; value <= 9; value++) {
    if (valid_position(row, col, value)) {
      board[row][col] = value;
      if (solve_sudoku()) return 1;
      board[row][col] = 0; // Backtrack
    }
  }
  return 0;
}

int main() {
  // Initialize the Sudoku board
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      board[i][j] = 0;
    }
  }

  // Set the values for the given Sudoku board
  board[0][0] = 5;
  board[0][1] = 3;
  board[0][4] = 7;
  board[0][5] = 9;
  board[1][0] = 6;
  board[1][3] = 1;
  board[1][5] = 5;
  board[1][8] = 9;
  board[2][1] = 9;
  board[2][2] = 8;
  board[2][7] = 6;
  board[3][0] = 8;
  board[3][4] = 6;
  board[3][8] = 3;
  board[4][0] = 4;
  board[4][3] = 8;
  board[4][5] = 3;
  board[4][8] = 1;
  board[5][0] = 7;
  board[5][4] = 2;
  board[5][8] = 6;
  board[6][0] = 2;
  board[6][1] = 6;
  board[6][6] = 2;
  board[6][7] = 8;
  board[7][0] = 1;
  board[7][3] = 9;
  board[7][5] = 5;
  board[7][8] = 8;
  board[8][1] = 5;
  board[8][2] = 9;
  board[8][7] = 7;

  // Solve the Sudoku board
  solve_sudoku();

  // Print the solved Sudoku board
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}