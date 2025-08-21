//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int value;
  int possibilities;
  int possible_values[9];
} cell;

typedef struct {
  cell cells[9][9];
} puzzle;

void print_puzzle(puzzle *p) {
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      printf("%d ", p->cells[i][j].value);
    }
    printf("\n");
  }
}

int is_valid_move(puzzle *p, int row, int col, int value) {
  // Check row
  for (int i = 0; i < 9; i++) {
    if (p->cells[row][i].value == value) {
      return 0;
    }
  }

  // Check column
  for (int i = 0; i < 9; i++) {
    if (p->cells[i][col].value == value) {
      return 0;
    }
  }

  // Check box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (p->cells[i][j].value == value) {
        return 0;
      }
    }
  }

  return 1;
}

int solve_puzzle(puzzle *p) {
  // Find an empty cell
  int row = -1;
  int col = -1;
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (p->cells[i][j].value == 0) {
        row = i;
        col = j;
        break;
      }
    }
  }

  // If no empty cells, the puzzle is solved
  if (row == -1 && col == -1) {
    return 1;
  }

  // Try all possible values for the empty cell
  for (int value = 1; value <= 9; value++) {
    // If the value is valid, set it and try to solve the rest of the puzzle
    if (is_valid_move(p, row, col, value)) {
      p->cells[row][col].value = value;
      if (solve_puzzle(p)) {
        return 1;
      }
      // If the puzzle is not solved, reset the value to 0
      p->cells[row][col].value = 0;
    }
  }

  // If no valid values were found, there is no solution
  return 0;
}

int main() {
  // Create a puzzle
  puzzle p;
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      p.cells[i][j].value = 0;
      p.cells[i][j].possibilities = 9;
      for (int k = 0; k < 9; k++) {
        p.cells[i][j].possible_values[k] = k + 1;
      }
    }
  }

  // Solve the puzzle
  if (solve_puzzle(&p)) {
    print_puzzle(&p);
  } else {
    printf("No solution found.\n");
  }

  return 0;
}