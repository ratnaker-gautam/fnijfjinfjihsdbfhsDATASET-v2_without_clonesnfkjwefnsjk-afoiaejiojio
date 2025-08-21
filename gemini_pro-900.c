//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9

int main() {
  int board[N][N];
  int solved[N][N];

  // Initialize the board with zeros
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      board[i][j] = 0;
      solved[i][j] = 0;
    }
  }

  // Read the input board from the user
  printf("Enter the Sudoku board:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      scanf("%d", &board[i][j]);
    }
  }

  // Solve the Sudoku board
  solve(board);

  // Print the solved board
  printf("The solved board is:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", solved[i][j]);
    }
    printf("\n");
  }

  return 0;
}

int solve(int board[N][N]) {
  int row, col;

  // Find an empty cell
  for (row = 0; row < N; row++) {
    for (col = 0; col < N; col++) {
      if (board[row][col] == 0) {
        goto found;
      }
    }
  }

  // No empty cells, the board is solved
  return 1;

found:

  // Try all possible values for the empty cell
  for (int value = 1; value <= N; value++) {
    // Check if the value is valid
    if (is_valid(board, row, col, value)) {
      // Set the value in the board
      board[row][col] = value;

      // Solve the rest of the board
      if (solve(board)) {
        // The board is solved, return true
        return 1;
      } else {
        // The board is not solved, reset the value
        board[row][col] = 0;
      }
    }
  }

  // No valid values for the empty cell, the board is not solvable
  return 0;
}

int is_valid(int board[N][N], int row, int col, int value) {
  // Check row
  for (int i = 0; i < N; i++) {
    if (board[row][i] == value) {
      return 0;
    }
  }

  // Check column
  for (int i = 0; i < N; i++) {
    if (board[i][col] == value) {
      return 0;
    }
  }

  // Check box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
    for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
      if (board[i][j] == value) {
        return 0;
      }
    }
  }

  // The value is valid
  return 1;
}