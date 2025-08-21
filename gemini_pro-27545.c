//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 9

// Declare the puzzle board.
int board[BOARD_SIZE][BOARD_SIZE];

// Declare the stack of possible values for each cell.
int stack[BOARD_SIZE][BOARD_SIZE][BOARD_SIZE];

// Push a value onto the stack for a cell.
void push(int row, int col, int value) {
  stack[row][col][value] = 1;
}

// Pop a value from the stack for a cell.
int pop(int row, int col) {
  int value;

  // Find the next value on the stack that is not zero.
  for (value = 1; value <= BOARD_SIZE; value++) {
    if (stack[row][col][value]) {
      break;
    }
  }

  // If there is no next value, return -1.
  if (value > BOARD_SIZE) {
    return -1;
  }

  // Otherwise, return the value and remove it from the stack.
  stack[row][col][value] = 0;
  return value;
}

// Check if a value is valid for a cell.
int is_valid(int row, int col, int value) {
  // Check if the value is already in the row.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[row][i] == value) {
      return 0;
    }
  }

  // Check if the value is already in the column.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][col] == value) {
      return 0;
    }
  }

  // Check if the value is already in the box.
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[box_row * 3 + i][box_col * 3 + j] == value) {
        return 0;
      }
    }
  }

  // If the value is not already in the row, column, or box, it is valid.
  return 1;
}

// Solve the puzzle board.
int solve() {
  // Loop through the cells of the board.
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      // If the cell is empty, try to fill it in.
      if (board[row][col] == 0) {
        // Loop through the possible values for the cell.
        for (int value = 1; value <= BOARD_SIZE; value++) {
          // If the value is valid, push it onto the stack.
          if (is_valid(row, col, value)) {
            push(row, col, value);
          }
        }

        // Pop a value from the stack and try to fill it in the cell.
        while ((board[row][col] = pop(row, col)) != -1) {
          // If the value is valid, continue solving the puzzle.
          if (solve()) {
            return 1;
          }
        }

        // If no value is valid, backtrack.
        return 0;
      }
    }
  }

  // If all cells are filled in, the puzzle is solved.
  return 1;
}

// Print the puzzle board.
void print_board() {
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      printf("%d ", board[row][col]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the puzzle board.
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      board[row][col] = 0;
    }
  }

  // Solve the puzzle board.
  if (solve()) {
    // Print the solution.
    print_board();
  } else {
    // The puzzle is unsolvable.
    printf("The puzzle is unsolvable.\n");
  }

  return 0;
}