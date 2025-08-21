//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: retro
/* Retro Sudoku Solver a.k.a. "The Grid Inspector" - A Compendium of Arcane Algorithmic Prowess */

#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 9
#define BOX_SIZE 3

struct Cell {
  int value;
  int possibilities;
  int mask;
};

struct SudokuGrid {
  struct Cell grid[GRID_SIZE][GRID_SIZE];
};

/* Print the Sudoku grid */
void print_grid(struct SudokuGrid *grid) {
  printf("╔═══╤═══╤═══╦═══╤═══╤═══╦═══╤═══╤═══╗\n");
  for (int i = 0; i < GRID_SIZE; i++) {
    printf("║ ");
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid->grid[i][j].value != 0) {
        printf("%d ", grid->grid[i][j].value);
      } else {
        printf("  ");
      }
      if ((j + 1) % BOX_SIZE == 0) {
        printf("║ ");
      }
    }
    printf("\n");
    if ((i + 1) % BOX_SIZE == 0) {
      printf("╠═══╪═══╪═══╬═══╪═══╪═══╬═══╪═══╪═══╣\n");
    }
  }
  printf("╚═══╧═══╧═══╩═══╧═══╧═══╩═══╧═══╧═══╝\n");
}

/* Check if the given value is valid in the given row */
int is_valid_row(struct SudokuGrid *grid, int row, int value) {
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid->grid[row][i].value == value) {
      return 0;
    }
  }
  return 1;
}

/* Check if the given value is valid in the given column */
int is_valid_column(struct SudokuGrid *grid, int column, int value) {
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid->grid[i][column].value == value) {
      return 0;
    }
  }
  return 1;
}

/* Check if the given value is valid in the given box */
int is_valid_box(struct SudokuGrid *grid, int row, int column, int value) {
  int box_row = (row / BOX_SIZE) * BOX_SIZE;
  int box_column = (column / BOX_SIZE) * BOX_SIZE;
  for (int i = 0; i < BOX_SIZE; i++) {
    for (int j = 0; j < BOX_SIZE; j++) {
      if (grid->grid[box_row + i][box_column + j].value == value) {
        return 0;
      }
    }
  }
  return 1;
}

/* Check if the given value is valid in the given cell */
int is_valid_cell(struct SudokuGrid *grid, int row, int column, int value) {
  return is_valid_row(grid, row, value) && is_valid_column(grid, column, value) && is_valid_box(grid, row, column, value);
}

/* Solve the Sudoku grid using backtracking */
int solve_sudoku(struct SudokuGrid *grid) {
  for (int row = 0; row < GRID_SIZE; row++) {
    for (int column = 0; column < GRID_SIZE; column++) {
      if (grid->grid[row][column].value == 0) {
        for (int value = 1; value <= GRID_SIZE; value++) {
          if (is_valid_cell(grid, row, column, value)) {
            grid->grid[row][column].value = value;
            if (solve_sudoku(grid)) {
              return 1;
            } else {
              grid->grid[row][column].value = 0;
            }
          }
        }
        return 0;
      }
    }
  }
  return 1;
}

/* Generate a random Sudoku grid */
void generate_sudoku(struct SudokuGrid *grid) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid->grid[i][j].value = 0;
      grid->grid[i][j].possibilities = (1 << GRID_SIZE) - 1;
      grid->grid[i][j].mask = 0;
    }
  }
  solve_sudoku(grid);
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int n = rand() % 2;
      if (n == 1) {
        grid->grid[i][j].value = 0;
        grid->grid[i][j].possibilities = 0;
        grid->grid[i][j].mask = 0;
      }
    }
  }
}

int main() {
  struct SudokuGrid grid;
  generate_sudoku(&grid);
  print_grid(&grid);
  if (solve_sudoku(&grid)) {
    printf("Solved!\n");
    print_grid(&grid);
  } else {
    printf("No solution found.\n");
  }
  return 0;
}