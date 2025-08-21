//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: introspective
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Sudoku board dimensions
#define SIZE 9

// Check if a number is present in a row
bool is_in_row(int board[][SIZE], int row, int num) {
  for (int col = 0; col < SIZE; col++) {
    if (board[row][col] == num) {
      return true;
    }
  }
  return false;
}

// Check if a number is present in a column
bool is_in_col(int board[][SIZE], int col, int num) {
  for (int row = 0; row < SIZE; row++) {
    if (board[row][col] == num) {
      return true;
    }
  }
  return false;
}

// Check if a number is present in a box
bool is_in_box(int board[][SIZE], int box_row, int box_col, int num) {
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      if (board[box_row + row][box_col + col] == num) {
        return true;
      }
    }
  }
  return false;
}

// Check if a number is safe to place in a cell
bool is_safe(int board[][SIZE], int row, int col, int num) {
  return !is_in_row(board, row, num) &&
         !is_in_col(board, col, num) &&
         !is_in_box(board, row - row % 3, col - col % 3, num);
}

// Find an empty cell
bool find_empty_cell(int board[][SIZE], int* row, int* col) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        *row = i;
        *col = j;
        return true;
      }
    }
  }
  return false;
}

// Solve the Sudoku puzzle
bool solve_sudoku(int board[][SIZE]) {
  int row, col;

  // If there is no empty cell, the puzzle is solved
  if (!find_empty_cell(board, &row, &col)) {
    return true;
  }

  // Try all possible numbers for the empty cell
  for (int num = 1; num <= SIZE; num++) {
    // If the number is safe to place in the cell, place it
    if (is_safe(board, row, col, num)) {
      board[row][col] = num;

      // Recursively solve the puzzle with the number placed
      if (solve_sudoku(board)) {
        return true;
      }

      // If the puzzle could not be solved with the number placed,
      // remove the number and try the next number
      board[row][col] = 0;
    }
  }

  // If no number could lead to a solution, the puzzle is unsolvable
  return false;
}

// Print the Sudoku puzzle
void print_sudoku(int board[][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    if (i % 3 == 0) {
      printf("- - - - - - - - - - - -\n");
    }
    for (int j = 0; j < SIZE; j++) {
      if (j % 3 == 0) {
        printf("| ");
      }
      printf("%d ", board[i][j]);
    }
    printf("|\n");
  }
  printf("- - - - - - - - - - - -\n");
}

int main() {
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

  if (!solve_sudoku(board)) {
    printf("The puzzle is unsolvable.\n");
  }

  print_sudoku(board);

  return 0;
}