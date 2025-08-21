//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define SUDOKU_SIZE 9

// A sudoku board is a 2D array of integers, where each integer represents the value of a cell in the board.
int sudoku[SUDOKU_SIZE][SUDOKU_SIZE];

// A stack is a data structure that stores a list of items in a last-in, first-out (LIFO) manner.
struct stack {
  int *data;
  int size;
  int top;
};

// Initializes a stack with the given size.
struct stack *init_stack(int size) {
  struct stack *stack = malloc(sizeof(struct stack));
  stack->data = malloc(sizeof(int) * size);
  stack->size = size;
  stack->top = -1;
  return stack;
}

// Pushes an item onto the stack.
void push(struct stack *stack, int item) {
  if (stack->top == stack->size - 1) {
    printf("Error: stack overflow.\n");
    exit(1);
  }
  stack->top++;
  stack->data[stack->top] = item;
}

// Pops an item from the stack.
int pop(struct stack *stack) {
  if (stack->top == -1) {
    printf("Error: stack underflow.\n");
    exit(1);
  }
  stack->top--;
  return stack->data[stack->top + 1];
}

// Checks if a given number is already present in a row.
int check_row(int row, int number) {
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    if (sudoku[row][i] == number) {
      return 1;
    }
  }
  return 0;
}

// Checks if a given number is already present in a column.
int check_column(int column, int number) {
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    if (sudoku[i][column] == number) {
      return 1;
    }
  }
  return 0;
}

// Checks if a given number is already present in a 3x3 subgrid.
int check_subgrid(int row, int column, int number) {
  int start_row = row - row % 3;
  int start_column = column - column % 3;
  for (int i = start_row; i < start_row + 3; i++) {
    for (int j = start_column; j < start_column + 3; j++) {
      if (sudoku[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Checks if a given number can be placed in a given cell.
int is_safe(int row, int column, int number) {
  return !check_row(row, number) && !check_column(column, number) && !check_subgrid(row, column, number);
}

// Solves the sudoku puzzle using a backtracking algorithm.
int solve_sudoku(struct stack *stack) {
  if (stack->top == SUDOKU_SIZE * SUDOKU_SIZE - 1) {
    return 1;
  }
  int row = stack->data[stack->top] / SUDOKU_SIZE;
  int column = stack->data[stack->top] % SUDOKU_SIZE;
  if (sudoku[row][column] != 0) {
    return solve_sudoku(stack);
  }
  for (int number = 1; number <= SUDOKU_SIZE; number++) {
    if (is_safe(row, column, number)) {
      sudoku[row][column] = number;
      push(stack, row * SUDOKU_SIZE + column);
      if (solve_sudoku(stack)) {
        return 1;
      }
      pop(stack);
      sudoku[row][column] = 0;
    }
  }
  return 0;
}

// Prints the sudoku puzzle.
void print_sudoku() {
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    for (int j = 0; j < SUDOKU_SIZE; j++) {
      printf("%d ", sudoku[i][j]);
    }
    printf("\n");
  }
}

// Main function.
int main() {
  // Initialize the sudoku puzzle.
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    for (int j = 0; j < SUDOKU_SIZE; j++) {
      sudoku[i][j] = 0;
    }
  }

  // Read the sudoku puzzle from the user.
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    for (int j = 0; j < SUDOKU_SIZE; j++) {
      scanf("%d", &sudoku[i][j]);
    }
  }

  // Initialize the stack.
  struct stack *stack = init_stack(SUDOKU_SIZE * SUDOKU_SIZE);

  // Solve the sudoku puzzle.
  if (solve_sudoku(stack)) {
    printf("Solved sudoku puzzle:\n");
    print_sudoku();
  } else {
    printf("Unsolvable sudoku puzzle.\n");
  }

  // Free the stack.
  free(stack->data);
  free(stack);

  return 0;
}