//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 9

// Our trusty Sudoku board
int board[BOARD_SIZE][BOARD_SIZE];

// Helper function to check if a number is valid in a row
bool is_valid_in_row(int row, int num) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[row][i] == num)
      return false;
  }
  return true;
}

// Helper function to check if a number is valid in a column
bool is_valid_in_column(int col, int num) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][col] == num)
      return false;
  }
  return true;
}

// Helper function to check if a number is valid in a 3x3 box
bool is_valid_in_box(int row, int col, int num) {
  int box_row = (row / 3) * 3;
  int box_col = (col / 3) * 3;

  for (int i = box_row; i < box_row + 3; i++) {
    for (int j = box_col; j < box_col + 3; j++) {
      if (board[i][j] == num)
        return false;
    }
  }
  return true;
}

// Here's the magic! Our recursive Sudoku solver
bool solve_sudoku(int row, int col) {
  // Base case: We've filled the entire board!
  if (row == BOARD_SIZE && col == BOARD_SIZE) {
    return true;
  }

  // We've reached the end of a row, so move to the next one
  if (col == BOARD_SIZE) {
    row++;
    col = 0;
  }

  // If the current cell is already filled, just move on
  if (board[row][col] != 0)
    return solve_sudoku(row, col + 1);

  // Try all possible numbers for the current cell
  for (int num = 1; num <= BOARD_SIZE; num++) {
    if (is_valid_in_row(row, num) && is_valid_in_column(col, num) && is_valid_in_box(row, col, num)) {
      board[row][col] = num;

      // Boom! We've found a solution. Recurse and see if we can solve the rest
      if (solve_sudoku(row, col + 1))
        return true;

      // Oh, no! That didn't work. Reset the cell and try again
      board[row][col] = 0;
    }
  }

  // No valid numbers found. Dead end!
  return false;
}

int main() {
  // Let's initialize our puzzle with some tricky numbers
  board[0][0] = 5;
  board[0][2] = 6;
  board[0][3] = 1;
  board[1][0] = 6;
  board[1][1] = 1;
  board[1][5] = 2;
  board[1][8] = 3;
  board[2][4] = 3;
  board[2][5] = 5;
  board[2][8] = 4;
  board[3][2] = 7;
  board[3][6] = 8;
  board[3][8] = 9;
  board[4][1] = 8;
  board[4][3] = 9;
  board[4][5] = 7;
  board[5][4] = 1;
  board[5][6] = 2;
  board[5][7] = 5;
  board[6][0] = 9;
  board[6][2] = 3;
  board[6][4] = 5;
  board[7][1] = 5;
  board[7][3] = 7;
  board[7][4] = 2;
  board[8][0] = 3;
  board[8][1] = 9;
  board[8][6] = 1;

  // Time to unleash our solver!
  if (solve_sudoku(0, 0)) {
    printf("Ta-da! Here's the solved puzzle:\n");
    // Show off the solved puzzle in style
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        printf("%d ", board[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("Oh no! This puzzle is unsolvable!\n");
  }

  return 0;
}