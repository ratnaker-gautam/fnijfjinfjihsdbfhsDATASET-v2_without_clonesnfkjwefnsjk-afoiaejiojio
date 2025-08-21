//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// The sudoku board
int board[9][9];

// The possible values for each cell
int possibilities[9][9][9];

// The number of possible values for each cell
int num_possibilities[9][9];

// The number of times each value appears in each row
int row_counts[9][9];

// The number of times each value appears in each column
int col_counts[9][9];

// The number of times each value appears in each box
int box_counts[9][9];

// A stack of cells to be processed
int stack[81];
int stack_top = 0;

// A function to initialize the sudoku board
void init_board() {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      board[i][j] = 0;
      for (int k = 0; k < 9; k++) {
        possibilities[i][j][k] = 1;
      }
      num_possibilities[i][j] = 9;
      row_counts[i][j] = 0;
      col_counts[i][j] = 0;
      box_counts[i][j] = 0;
    }
  }
}

// A function to print the sudoku board
void print_board() {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// A function to check if a value is possible for a cell
int is_possible(int row, int col, int value) {
  return possibilities[row][col][value - 1];
}

// A function to remove a value from the list of possibilities for a cell
void remove_possibility(int row, int col, int value) {
  possibilities[row][col][value - 1] = 0;
  num_possibilities[row][col]--;
}

// A function to add a value to the list of possibilities for a cell
void add_possibility(int row, int col, int value) {
  possibilities[row][col][value - 1] = 1;
  num_possibilities[row][col]++;
}

// A function to update the counts of values in a row, column, and box
void update_counts(int row, int col, int value) {
  row_counts[row][value - 1]++;
  col_counts[col][value - 1]++;
  box_counts[row / 3 * 3 + col / 3][value - 1]++;
}

// A function to remove the counts of values in a row, column, and box
void remove_counts(int row, int col, int value) {
  row_counts[row][value - 1]--;
  col_counts[col][value - 1]--;
  box_counts[row / 3 * 3 + col / 3][value - 1]--;
}

// A function to push a cell onto the stack
void push(int row, int col) {
  stack[stack_top++] = row * 9 + col;
}

// A function to pop a cell from the stack
int pop() {
  return stack[--stack_top];
}

// A function to solve the sudoku puzzle
int solve_sudoku() {
  // Initialize the stack
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (board[i][j] == 0) {
        push(i, j);
      }
    }
  }

  // While the stack is not empty
  while (stack_top > 0) {
    // Pop a cell from the stack
    int cell = pop();
    int row = cell / 9;
    int col = cell % 9;

    // If the cell has no possible values, then the puzzle is unsolvable
    if (num_possibilities[row][col] == 0) {
      return 0;
    }

    // For each possible value for the cell
    for (int value = 1; value <= 9; value++) {
      // If the value is possible for the cell
      if (is_possible(row, col, value)) {
        // Set the value of the cell
        board[row][col] = value;

        // Update the counts of values in the row, column, and box
        update_counts(row, col, value);

        // Push the cell onto the stack
        push(row, col);

        // If the puzzle is solved, then return 1
        if (stack_top == 0) {
          return 1;
        }

        // If the puzzle is not solved, then pop the cell from the stack
        // and remove the value from the list of possibilities for the cell
        else {
          pop();
          remove_counts(row, col, value);
          remove_possibility(row, col, value);
        }
      }
    }
  }

  // If the stack is empty, then the puzzle is unsolvable
  return 0;
}

int main() {
  // Initialize the sudoku board
  init_board();

  // Print the sudoku board
  print_board();

  // Solve the sudoku puzzle
  int solved = solve_sudoku();

  // Print the solution
  if (solved) {
    print_board();
  } else {
    printf("The puzzle is unsolvable.\n");
  }

  return 0;
}