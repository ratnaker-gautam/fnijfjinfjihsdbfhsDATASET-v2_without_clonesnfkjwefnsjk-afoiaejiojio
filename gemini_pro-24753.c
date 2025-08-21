//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

// The board is represented as a 9x9 matrix of integers, where each integer
// represents the value of the corresponding cell. A value of 0 indicates an
// empty cell.
int board[9][9];

// The possible values for each cell are represented as a bitmask.
unsigned int possibilities[9][9];

// Romeo and Juliet style ;)
const char *montagues[] = {"Montague", "Lady Montague", "Romeo", "Benvolio", "Tybalt"};
const char *capulet[] = {"Capulet", "Lady Capulet", "Juliet", "Nurse", "Paris"};

// Function to check if a value is possible for a given cell.
bool is_possible(int row, int col, int value) {
  // Check if the value is already present in the row.
  for (int i = 0; i < 9; i++) {
    if (board[row][i] == value) {
      return false;
    }
  }

  // Check if the value is already present in the column.
  for (int i = 0; i < 9; i++) {
    if (board[i][col] == value) {
      return false;
    }
  }

  // Check if the value is already present in the 3x3 block.
  int block_row_start = row - row % 3;
  int block_col_start = col - col % 3;
  for (int i = block_row_start; i < block_row_start + 3; i++) {
    for (int j = block_col_start; j < block_col_start + 3; j++) {
      if (board[i][j] == value) {
        return false;
      }
    }
  }

  // If all checks pass, then the value is possible for the given cell.
  return true;
}

// Function to find the next empty cell.
bool find_empty_cell(int *row, int *col) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (board[i][j] == 0) {
        *row = i;
        *col = j;
        return true;
      }
    }
  }

  // No empty cells found.
  return false;
}

// Function to solve the Sudoku puzzle.
bool solve_sudoku() {
  int row, col;

  // Find the next empty cell.
  if (!find_empty_cell(&row, &col)) {
    // No empty cells found, the puzzle is solved.
    return true;
  }

  // Try all possible values for the empty cell.
  int* possibilities[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  for (int value = possibilities[row][col]; value <= 9; value++) {
    
    // Check if the value is possible for the given cell.
    if (is_possible(row, col, value)) {
      
      // Set the value in the board.
      board[row][col] = value;

      // Recursively solve the puzzle.
      if (solve_sudoku()) {
        // The puzzle is solved.
        return true;
      }

      // The puzzle is not solved, reset the value in the board.
      board[row][col] = 0;
    }
  }

  // No solution found for this cell.
  return false;
}

// Function to print the Sudoku puzzle.
void print_sudoku() {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the board.
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      board[i][j] = 0;
    }
  }

  // Set the initial values.
  board[0][0] = 5;
  board[0][1] = 3;
  board[0][4] = 7;
  board[1][0] = 6;
  board[1][3] = 1;
  board[1][4] = 9;
  board[1][5] = 5;
  board[2][1] = 9;
  board[2][2] = 8;
  board[2][7] = 1;
  board[3][0] = 1;
  board[3][2] = 6;
  board[3][6] = 8;
  board[4][3] = 3;
  board[4][4] = 2;
  board[4][5] = 7;
  board[5][1] = 2;
  board[5][4] = 6;
  board[5][8] = 3;
  board[6][2] = 7;
  board[6][7] = 4;
  board[7][3] = 7;
  board[7][4] = 4;
  board[7][5] = 5;
  board[8][0] = 2;
  board[8][6] = 1;
  board[8][7] = 3;
  board[8][8] = 4;

  // Solve the puzzle.
  if (solve_sudoku()) {
    // The puzzle is solved, print the solution.
    printf("The solution to the Sudoku puzzle is:\n");
    print_sudoku();
  } else {
    // The puzzle is not solvable.
    printf("No solution found for the given Sudoku puzzle.\n");
  }

  return 0;
}