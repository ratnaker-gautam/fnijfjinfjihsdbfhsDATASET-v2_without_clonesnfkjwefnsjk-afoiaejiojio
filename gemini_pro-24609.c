//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>

#define SUDOKU_SIZE 9

typedef struct {
  int value;
  int possibilities;
} cell_t;

typedef struct {
  cell_t cells[SUDOKU_SIZE][SUDOKU_SIZE];
} sudoku_t;

void print_sudoku(sudoku_t *sudoku) {
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    for (int j = 0; j < SUDOKU_SIZE; j++) {
      printf("%d ", sudoku->cells[i][j].value);
    }
    printf("\n");
  }
}

int is_valid_move(sudoku_t *sudoku, int row, int col, int value) {
  // Check if the value is already present in the row.
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    if (sudoku->cells[row][i].value == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column.
  for (int i = 0; i < SUDOKU_SIZE; i++) {
    if (sudoku->cells[i][col].value == value) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 box.
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (sudoku->cells[i][j].value == value) {
        return 0;
      }
    }
  }
  
  return 1;
}

int solve_sudoku(sudoku_t *sudoku) {
  for (int row = 0; row < SUDOKU_SIZE; row++) {
    for (int col = 0; col < SUDOKU_SIZE; col++) {
      if (sudoku->cells[row][col].value == 0) {
        for (int value = 1; value <= SUDOKU_SIZE; value++) {
          if (is_valid_move(sudoku, row, col, value)) {
            sudoku->cells[row][col].value = value;
            if (solve_sudoku(sudoku)) {
              return 1;
            } else {
              sudoku->cells[row][col].value = 0;
            }
          }
        }
        return 0;
      }
    }
  }
  return 1;
}

int main() {
  sudoku_t sudoku = {
    {{0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0}}
  };
  
  if (solve_sudoku(&sudoku)) {
    print_sudoku(&sudoku);
  } else {
    printf("No solution found.\n");
  }
  
  return 0;
}