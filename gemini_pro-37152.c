//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 9
#define BOX_SIZE 3

typedef struct {
  int value;
  int possibilities;
} Cell;

Cell grid[GRID_SIZE][GRID_SIZE];

int main() {
  // Initialize the grid with zeros
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j].value = 0;
      grid[i][j].possibilities = 0b111111111;
    }
  }

  // Read the input grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      scanf("%d", &grid[i][j].value);
      if (grid[i][j].value != 0) {
        grid[i][j].possibilities = 1 << (grid[i][j].value - 1);
      }
    }
  }

  // Solve the grid using backtracking
  if (solve_sudoku(0, 0)) {
    // Print the solved grid
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        printf("%d ", grid[i][j].value);
      }
      printf("\n");
    }
  } else {
    printf("No solution found.\n");
  }

  return 0;
}

int solve_sudoku(int row, int col) {
  // If we have reached the end of the grid, we have solved the puzzle
  if (row == GRID_SIZE - 1 && col == GRID_SIZE) {
    return 1;
  }

  // If we have reached the end of a row, move to the next row
  if (col == GRID_SIZE) {
    row++;
    col = 0;
  }

  // If the current cell is already filled, move to the next cell
  if (grid[row][col].value != 0) {
    return solve_sudoku(row, col + 1);
  }

  // Try all possible values for the current cell
  for (int value = 1; value <= GRID_SIZE; value++) {
    // Check if the value is possible in the current cell
    if (is_possible(row, col, value)) {
      // Set the value in the current cell
      grid[row][col].value = value;

      // Recursively solve the rest of the grid
      if (solve_sudoku(row, col + 1)) {
        return 1;
      }

      // If the recursive call failed, reset the value in the current cell
      grid[row][col].value = 0;
    }
  }

  // If none of the possible values worked, there is no solution
  return 0;
}

int is_possible(int row, int col, int value) {
  // Check if the value is already present in the row
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[row][i].value == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[i][col].value == value) {
      return 0;
    }
  }

  // Check if the value is already present in the box
  int box_row = row / BOX_SIZE;
  int box_col = col / BOX_SIZE;
  for (int i = box_row * BOX_SIZE; i < box_row * BOX_SIZE + BOX_SIZE; i++) {
    for (int j = box_col * BOX_SIZE; j < box_col * BOX_SIZE + BOX_SIZE; j++) {
      if (grid[i][j].value == value) {
        return 0;
      }
    }
  }

  // The value is possible in the current cell
  return 1;
}