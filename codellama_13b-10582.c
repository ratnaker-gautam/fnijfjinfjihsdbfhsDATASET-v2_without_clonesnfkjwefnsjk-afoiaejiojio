//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: automated
// C program to solve a Sudoku puzzle

#include <stdio.h>

// Define the size of the Sudoku board
#define N 9

// Define the type of the Sudoku board
typedef char board[N][N];

// Function to check if a value is present in a row
int row_check(board b, int row, int val) {
  for (int i = 0; i < N; i++) {
    if (b[row][i] == val) {
      return 1;
    }
  }
  return 0;
}

// Function to check if a value is present in a column
int col_check(board b, int col, int val) {
  for (int i = 0; i < N; i++) {
    if (b[i][col] == val) {
      return 1;
    }
  }
  return 0;
}

// Function to check if a value is present in a 3x3 square
int square_check(board b, int row, int col, int val) {
  int start_row = (row / 3) * 3;
  int start_col = (col / 3) * 3;
  for (int i = start_row; i < start_row + 3; i++) {
    for (int j = start_col; j < start_col + 3; j++) {
      if (b[i][j] == val) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to check if a value is valid in a given position
int valid_value(board b, int row, int col, int val) {
  if (row_check(b, row, val) || col_check(b, col, val) || square_check(b, row, col, val)) {
    return 0;
  }
  return 1;
}

// Function to solve a Sudoku puzzle
void solve_sudoku(board b) {
  // Find the first empty cell
  int row, col;
  for (row = 0; row < N; row++) {
    for (col = 0; col < N; col++) {
      if (b[row][col] == '.') {
        break;
      }
    }
    if (col < N) {
      break;
    }
  }
  // If no empty cell is found, the puzzle is solved
  if (row == N && col == N) {
    return;
  }
  // Try each possible value in the empty cell
  for (int val = 1; val <= 9; val++) {
    if (valid_value(b, row, col, val)) {
      b[row][col] = val + '0';
      solve_sudoku(b);
      b[row][col] = '.';
    }
  }
}

int main() {
  // Define the Sudoku board
  board b = {{'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'},
             {'.', '.', '.', '.', '.', '.', '.', '.', '.'}};
  // Solve the Sudoku puzzle
  solve_sudoku(b);
  // Print the solved Sudoku board
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%c ", b[i][j]);
    }
    printf("\n");
  }
  return 0;
}