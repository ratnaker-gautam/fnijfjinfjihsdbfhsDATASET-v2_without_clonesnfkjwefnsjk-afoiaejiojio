//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: sophisticated
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define N 9

// check if a number is present in a given row/column/box
bool is_present_in_row(int board[N][N], int row, int number) {
  for (int i = 0; i < N; i++) {
    if (board[row][i] == number) {
      return true;
    }
  }
  return false;
}

bool is_present_in_column(int board[N][N], int column, int number) {
  for (int i = 0; i < N; i++) {
    if (board[i][column] == number) {
      return true;
    }
  }
  return false;
}

bool is_present_in_box(int board[N][N], int box_row, int box_column, int number) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[box_row + i][box_column + j] == number) {
        return true;
      }
    }
  }
  return false;
}

// find the next empty cell
bool find_next_empty_cell(int board[N][N], int *row, int *column) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board[i][j] == 0) {
        *row = i;
        *column = j;
        return true;
      }
    }
  }
  return false;
}

// solve the Sudoku puzzle
bool solve_sudoku(int board[N][N]) {
  int row, column;

  // find the next empty cell
  if (!find_next_empty_cell(board, &row, &column)) {
    return true;
  }

  // try all possible numbers for the empty cell
  for (int number = 1; number <= N; number++) {
    // check if the number is present in the row/column/box
    if (!is_present_in_row(board, row, number) &&
        !is_present_in_column(board, column, number) &&
        !is_present_in_box(board, row - row % 3, column - column % 3, number)) {
      // place the number in the empty cell
      board[row][column] = number;

      // recursively solve the rest of the puzzle
      if (solve_sudoku(board)) {
        return true;
      }

      // if the rest of the puzzle cannot be solved, remove the number from the empty cell
      board[row][column] = 0;
    }
  }

  // if no number can be placed in the empty cell, the puzzle is unsolvable
  return false;
}

// print the Sudoku puzzle
void print_sudoku(int board[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // create a Sudoku puzzle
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

  // solve the Sudoku puzzle
  if (solve_sudoku(board)) {
    printf("The solved Sudoku puzzle is:\n");
    print_sudoku(board);
  } else {
    printf("The Sudoku puzzle cannot be solved.\n");
  }

  return 0;
}