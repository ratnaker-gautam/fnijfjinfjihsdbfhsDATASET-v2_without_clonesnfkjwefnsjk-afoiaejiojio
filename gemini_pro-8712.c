//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// A Sudoku puzzle is a 9x9 grid of numbers, with some cells already filled in.
// The goal is to fill in the remaining cells with numbers from 1 to 9,
// following certain rules:
//
// - Each row must contain all the numbers from 1 to 9.
// - Each column must contain all the numbers from 1 to 9.
// - Each 3x3 subgrid must contain all the numbers from 1 to 9.

// A Sudoku puzzle can be represented as a 9x9 array of integers, where each
// element represents the value of the corresponding cell. A value of 0 indicates
// that the cell is empty.

// This program solves Sudoku puzzles using a backtracking algorithm.
// The algorithm starts by trying to fill in the first empty cell with a number
// from 1 to 9. If the number is valid (i.e., it does not violate any of the
// rules), then the algorithm moves on to the next empty cell. If the number is
// not valid, then the algorithm tries the next number. If all the numbers from
// 1 to 9 have been tried and none of them are valid, then the algorithm backtracks
// to the previous empty cell and tries a different number.

// The algorithm continues in this manner until either all the cells have been
// filled in or there are no more valid moves. If all the cells have been filled
// in, then the puzzle has been solved. If there are no more valid moves, then
// the puzzle is unsolvable.

// The following function checks if a given number is valid for a given cell.
// The function takes three arguments:
//
// - puzzle: The Sudoku puzzle.
// - row: The row of the cell.
// - col: The column of the cell.
// - num: The number to check.
//
// The function returns a boolean value indicating whether or not the number is valid.

int is_valid(int puzzle[9][9], int row, int col, int num) {
  // Check if the number is already present in the row.
  for (int i = 0; i < 9; i++) {
    if (puzzle[row][i] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the column.
  for (int i = 0; i < 9; i++) {
    if (puzzle[i][col] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the 3x3 subgrid.
  int start_row = (row / 3) * 3;
  int start_col = (col / 3) * 3;
  for (int i = start_row; i < start_row + 3; i++) {
    for (int j = start_col; j < start_col + 3; j++) {
      if (puzzle[i][j] == num) {
        return 0;
      }
    }
  }

  // The number is valid.
  return 1;
}

// The following function solves a Sudoku puzzle using a backtracking algorithm.
// The function takes one argument:
//
// - puzzle: The Sudoku puzzle.
//
// The function returns a boolean value indicating whether or not the puzzle was
// solved.

int solve_sudoku(int puzzle[9][9]) {
  // Find the first empty cell.
  int row = 0;
  int col = 0;
  while (row < 9) {
    while (col < 9) {
      if (puzzle[row][col] == 0) {
        goto found;
      }
      col++;
    }
    col = 0;
    row++;
  }

found:

  // Try all the numbers from 1 to 9.
  for (int num = 1; num <= 9; num++) {
    // Check if the number is valid.
    if (is_valid(puzzle, row, col, num)) {
      // Fill in the cell with the number.
      puzzle[row][col] = num;

      // Solve the rest of the puzzle.
      if (solve_sudoku(puzzle)) {
        return 1;
      }

      // The rest of the puzzle could not be solved. Backtrack.
      puzzle[row][col] = 0;
    }
  }

  // All the numbers from 1 to 9 have been tried and none of them are valid.
  // Backtrack.
  return 0;
}

// The following function prints a Sudoku puzzle.
// The function takes one argument:
//
// - puzzle: The Sudoku puzzle.

void print_sudoku(int puzzle[9][9]) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", puzzle[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Create a Sudoku puzzle.
  int puzzle[9][9] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  // Solve the puzzle.
  if (solve_sudoku(puzzle)) {
    // Print the solved puzzle.
    print_sudoku(puzzle);
  } else {
    // The puzzle could not be solved.
    printf("The puzzle could not be solved.\n");
  }

  return 0;
}