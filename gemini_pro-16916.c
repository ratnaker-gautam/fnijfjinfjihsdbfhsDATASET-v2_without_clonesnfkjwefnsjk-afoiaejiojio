//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 9

// A Sudoku grid.
int grid[N][N];

// Check if a number can be placed in a cell.
bool is_safe(int row, int col, int num) {
  // Check the row.
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num) {
      return false;
    }
  }

  // Check the column.
  for (int i = 0; i < N; i++) {
    if (grid[i][col] == num) {
      return false;
    }
  }

  // Check the box.
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (grid[i][j] == num) {
        return false;
      }
    }
  }

  return true;
}

// Solve the Sudoku.
bool solve() {
  // Find an empty cell.
  int row, col;
  for (row = 0; row < N; row++) {
    for (col = 0; col < N; col++) {
      if (grid[row][col] == 0) {
        goto found;
      }
    }
  }

  // No empty cells, the Sudoku is solved.
  return true;

found:

  // Try all possible numbers for the empty cell.
  for (int num = 1; num <= N; num++) {
    if (is_safe(row, col, num)) {
      grid[row][col] = num;

      // Solve the rest of the Sudoku recursively.
      if (solve()) {
        return true;
      } else {
        // The recursive call failed, reset the cell to 0.
        grid[row][col] = 0;
      }
    }
  }

  // No possible numbers for the empty cell, backtrack.
  return false;
}

// Print the Sudoku.
void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
      if ((j + 1) % 3 == 0) {
        printf(" ");
      }
    }
    printf("\n");
    if ((i + 1) % 3 == 0) {
      printf("\n");
    }
  }
}

int main() {
  // Initialize the Sudoku grid.
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }

  // Read the Sudoku puzzle from the user.
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      scanf("%d", &grid[i][j]);
    }
  }

  // Solve the Sudoku.
  if (solve()) {
    // Print the solved Sudoku.
    print_grid();
  } else {
    // The Sudoku is unsolvable.
    printf("The Sudoku is unsolvable.\n");
  }

  return 0;
}