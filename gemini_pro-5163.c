//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: ephemeral
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9

// The Sudoku board
int board[N][N];

// The possible values for each cell
int possibilities[N][N][N];

// The number of possible values for each cell
int num_possibilities[N][N];

// The stack of cells to check
int stack[N * N];
int stack_ptr;

// The current cell being checked
int row, col;

// The current value being checked
int val;

// The number of solutions found
int solutions;

// Function to print the Sudoku board
void print_board() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a value is possible for a cell
bool is_possible(int row, int col, int val) {
  // Check if the value is already in the row
  for (int i = 0; i < N; i++) {
    if (board[row][i] == val) {
      return false;
    }
  }

  // Check if the value is already in the column
  for (int i = 0; i < N; i++) {
    if (board[i][col] == val) {
      return false;
    }
  }

  // Check if the value is already in the box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
    for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
      if (board[i][j] == val) {
        return false;
      }
    }
  }

  return true;
}

// Function to add a value to the stack
void push(int row, int col, int val) {
  stack[stack_ptr++] = row;
  stack[stack_ptr++] = col;
  stack[stack_ptr++] = val;
}

// Function to pop a value from the stack
void pop() {
  val = stack[--stack_ptr];
  col = stack[--stack_ptr];
  row = stack[--stack_ptr];
}

// Function to solve the Sudoku puzzle
void solve() {
  // Initialize the stack
  stack_ptr = 0;

  // Initialize the number of possible values for each cell
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      num_possibilities[i][j] = 0;
      for (int k = 1; k <= N; k++) {
        if (is_possible(i, j, k)) {
          possibilities[i][j][num_possibilities[i][j]++] = k;
        }
      }
    }
  }

  // While there are still cells to check
  while (stack_ptr > 0) {
    // Pop the next cell from the stack
    pop();

    // Increment the value being checked
    val++;

    // While the value is still possible for the cell
    while (val <= N && is_possible(row, col, val)) {
      // Set the value of the cell to the current value
      board[row][col] = val;

      // Push the next cell onto the stack
      for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
          if (board[i][j] == 0) {
            push(i, j, possibilities[i][j][0]);
          }
        }
      }

      // Return if a solution has been found
      if (stack_ptr == 0) {
        solutions++;
        print_board();
        return;
      }

      // Pop the next cell from the stack
      pop();

      // Increment the value being checked
      val++;
    }

    // If the value is no longer possible for the cell, reset the cell to 0
    board[row][col] = 0;
  }
}

// Function to main
int main() {
  // Initialize the Sudoku board
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      board[i][j] = 0;
    }
  }

  // Solve the Sudoku puzzle
  solve();

  // Print the number of solutions found
  printf("Solutions: %d\n", solutions);

  return 0;
}