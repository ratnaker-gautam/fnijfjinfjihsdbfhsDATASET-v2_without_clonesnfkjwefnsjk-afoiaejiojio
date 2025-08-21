//GEMINI-pro DATASET v1.0 Category: Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A structure to represent a cell in the grid.
typedef struct cell {
  int value;  // The value of the cell.
  int fixed;  // Whether the cell is fixed.
} cell;

// A structure to represent the game board.
typedef struct board {
  cell cells[9][9];  // The cells of the board.
} board;

// A function to initialize the game board.
void init_board(board *b) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      b->cells[i][j].value = 0;
      b->cells[i][j].fixed = 0;
    }
  }
}

// A function to print the game board.
void print_board(board *b) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", b->cells[i][j].value);
    }
    printf("\n");
  }
}

// A function to check if a move is valid.
int valid_move(board *b, int row, int col, int value) {
  // Check if the cell is fixed.
  if (b->cells[row][col].fixed) {
    return 0;
  }

  // Check if the value is already present in the row.
  for (int i = 0; i < 9; i++) {
    if (b->cells[row][i].value == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column.
  for (int i = 0; i < 9; i++) {
    if (b->cells[i][col].value == value) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 block.
  int block_row = row / 3;
  int block_col = col / 3;
  for (int i = block_row * 3; i < block_row * 3 + 3; i++) {
    for (int j = block_col * 3; j < block_col * 3 + 3; j++) {
      if (b->cells[i][j].value == value) {
        return 0;
      }
    }
  }

  // The move is valid.
  return 1;
}

// A function to solve the Sudoku puzzle. (and print it)
int solve_sudoku(board *b) {
  // Find the first empty cell.
  int row, col;
  for (row = 0; row < 9; row++) {
    for (col = 0; col < 9; col++) {
      if (b->cells[row][col].value == 0) {
        goto found;
      }
    }
  }
  // No empty cell found, the puzzle is solved.
  return 1;

  found:

  // Try all possible values for the empty cell.
  for (int value = 1; value <= 9; value++) {
    // Check if the move is valid.
    if (!valid_move(b, row, col, value)) {
      continue;
    }

    // Make the move.
    b->cells[row][col].value = value;

    // Recursively solve the puzzle.
    if (solve_sudoku(b)) {
      return 1;
    }

    // The move did not lead to a solution, so unmake it.
    b->cells[row][col].value = 0;
  }

  // No valid move found, the puzzle cannot be solved.
  return 0;
}

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Initialize the game board.
  board b;
  init_board(&b);

  // Generate a random Sudoku puzzle.
  for (int i = 0; i < 30;) {
    int row = rand() % 9;
    int col = rand() % 9;
    int value = rand() % 9 + 1;
    if (valid_move(&b, row, col, value)) {
      b.cells[row][col].value = value;
      b.cells[row][col].fixed = 1;
      i++;
    }
  }

  // Print the Sudoku puzzle.
  printf("Puzzle:\n");
  print_board(&b);

  // Solve the Sudoku puzzle.
  if (solve_sudoku(&b)) {
    printf("Solution:\n");
    print_board(&b);
  } else {
    printf("No solution found.\n");
  }

  return 0;
}