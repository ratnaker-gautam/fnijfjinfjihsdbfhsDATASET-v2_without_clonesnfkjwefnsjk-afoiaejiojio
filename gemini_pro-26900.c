//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define N 9

void print_board(int board[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

int is_safe(int board[N][N], int row, int col, int num) {
  // Check row
  for (int i = 0; i < N; i++) {
    if (board[row][i] == num) {
      return 0;
    }
  }

  // Check column
  for (int i = 0; i < N; i++) {
    if (board[i][col] == num) {
      return 0;
    }
  }

  // Check box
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

int solve_sudoku(int board[N][N]) {
  // Find the next empty cell
  int row = -1;
  int col = -1;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board[i][j] == 0) {
        row = i;
        col = j;
        break;
      }
    }
    if (row != -1) {
      break;
    }
  }

  // If there are no empty cells, the sudoku is solved
  if (row == -1) {
    return 1;
  }

  // Try all possible values for the empty cell
  for (int num = 1; num <= N; num++) {
    if (is_safe(board, row, col, num)) {
      // Set the cell value and try to solve the rest of the sudoku
      board[row][col] = num;
      if (solve_sudoku(board)) {
        return 1;
      } else {
        // If the sudoku is not solved, reset the cell value
        board[row][col] = 0;
      }
    }
  }

  // If none of the possible values work, the sudoku is unsolvable
  return 0;
}

int main() {
  // Define the sudoku board
  int board[N][N] = {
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

  // Print the unsolved sudoku
  printf("Unsolved Sudoku:\n");
  print_board(board);

  // Solve the sudoku
  if (solve_sudoku(board)) {
    printf("Solved Sudoku:\n");
    print_board(board);
  } else {
    printf("The sudoku is unsolvable.\n");
  }

  return 0;
}