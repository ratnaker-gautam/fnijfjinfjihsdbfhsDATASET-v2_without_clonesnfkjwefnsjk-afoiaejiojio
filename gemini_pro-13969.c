//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

// Print the Sudoku board
void print_board(int board[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Find an empty cell
int find_empty_cell(int board[SIZE][SIZE], int *row, int *col) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        *row = i;
        *col = j;
        return 1;
      }
    }
  }
  return 0;
}

// Check if the number is valid in the row
int is_valid_row(int board[SIZE][SIZE], int row, int num) {
  for (int i = 0; i < SIZE; i++) {
    if (board[row][i] == num) {
      return 0;
    }
  }
  return 1;
}

// Check if the number is valid in the column
int is_valid_col(int board[SIZE][SIZE], int col, int num) {
  for (int i = 0; i < SIZE; i++) {
    if (board[i][col] == num) {
      return 0;
    }
  }
  return 1;
}

// Check if the number is valid in the box
int is_valid_box(int board[SIZE][SIZE], int row, int col, int num) {
  int box_row = row / 3;
  int box_col = col / 3;

  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (board[i][j] == num) {
        return 0;
      }
    }
  }
  return 1;
}

// Solve the Sudoku board
int solve_sudoku(int board[SIZE][SIZE]) {
  int row, col;

  // Find an empty cell
  if (!find_empty_cell(board, &row, &col)) {
    return 1;
  }

  // Try all possible numbers
  for (int num = 1; num <= SIZE; num++) {
    // Check if the number is valid
    if (is_valid_row(board, row, num) && is_valid_col(board, col, num) && is_valid_box(board, row, col, num)) {
      // Set the number
      board[row][col] = num;

      // Solve the rest of the board
      if (solve_sudoku(board)) {
        return 1;
      }

      // If the rest of the board cannot be solved, reset the number
      board[row][col] = 0;
    }
  }

  // If none of the numbers worked, return false
  return 0;
}

int main() {
  // Initialize the board
  int board[SIZE][SIZE] = {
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

  // Solve the board
  if (solve_sudoku(board)) {
    printf("The solution is:\n");
    print_board(board);
  } else {
    printf("No solution exists.\n");
  }

  return 0;
}