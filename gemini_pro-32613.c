//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

// A Sudoku puzzle is a 9x9 grid of cells, each of which can contain a number from 1 to 9.
// The goal of the puzzle is to fill in the grid so that each row, column, and 3x3 box contains
// each number from 1 to 9 exactly once.

// A Sudoku board is represented as a 2D array of integers.
int board[9][9];

// A stack is used to keep track of the possible values for each cell.
int stack[9][9][10];

// A counter is used to keep track of the number of solutions found.
int solutions;

// A function to check if a given value is valid for a given cell.
int is_valid(int row, int col, int val) {
  // Check if the value is already present in the row.
  for (int i = 0; i < 9; i++) {
    if (board[row][i] == val) {
      return 0;
    }
  }

  // Check if the value is already present in the column.
  for (int i = 0; i < 9; i++) {
    if (board[i][col] == val) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 box.
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (board[i][j] == val) {
        return 0;
      }
    }
  }

  // The value is valid.
  return 1;
}

// A function to push a value onto the stack for a given cell.
void push(int row, int col, int val) {
  stack[row][col][val] = 1;
}

// A function to pop a value from the stack for a given cell.
void pop(int row, int col, int val) {
  stack[row][col][val] = 0;
}

// A function to solve a Sudoku puzzle.
void solve() {
  // Iterate over the cells in the puzzle.
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      // If the cell is already filled in, continue.
      if (board[row][col] != 0) {
        continue;
      }

      // Iterate over the possible values for the cell.
      for (int val = 1; val <= 9; val++) {
        // If the value is valid, push it onto the stack and recurse.
        if (is_valid(row, col, val)) {
          push(row, col, val);
          solve();
          // If the recursion returns without finding a solution, pop the value from the stack.
          pop(row, col, val);
        }
      }
    }
  }

  // If the recursion returns without finding a solution, the puzzle is unsolvable.
  if (solutions == 0) {
    printf("No solution found.\n");
  }
}

// A function to print a Sudoku puzzle.
void print_board() {
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      printf("%d ", board[row][col]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the Sudoku puzzle.
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      board[row][col] = 0;
    }
  }
  
  // Solve the Sudoku puzzle.
  solve();
  
  // Print the solution.
  print_board();
  
  return 0;
}