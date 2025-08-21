//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Grid size
#define N 9

// Function to print the grid
void printGrid(int grid[][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the grid is valid
bool isValid(int grid[][N]) {
  // Check for each row
  for (int i = 0; i < N; i++) {
    bool row[N] = {false};
    for (int j = 0; j < N; j++) {
      if (grid[i][j] != 0 && row[grid[i][j] - 1]) {
        return false;
      } else {
        row[grid[i][j] - 1] = true;
      }
    }
  }

  // Check for each column
  for (int j = 0; j < N; j++) {
    bool col[N] = {false};
    for (int i = 0; i < N; i++) {
      if (grid[i][j] != 0 && col[grid[i][j] - 1]) {
        return false;
      } else {
        col[grid[i][j] - 1] = true;
      }
    }
  }

  // Check for each 3x3 subgrid
  for (int i = 0; i < N; i += 3) {
    for (int j = 0; j < N; j += 3) {
      bool subgrid[N] = {false};
      for (int k = 0; k < 3; k++) {
        for (int l = 0; l < 3; l++) {
          if (grid[i + k][j + l] != 0 && subgrid[grid[i + k][j + l] - 1]) {
            return false;
          } else {
            subgrid[grid[i + k][j + l] - 1] = true;
          }
        }
      }
    }
  }

  return true;
}

// Function to solve the Sudoku puzzle
bool solveSudoku(int grid[][N]) {
  // If the grid is already solved, return true
  if (isValid(grid)) {
    return true;
  }

  // Find the first empty cell
  int row, col;
  for (row = 0; row < N; row++) {
    for (col = 0; col < N; col++) {
      if (grid[row][col] == 0) {
        goto found;
      }
    }
  }

found:

  // Try all possible values for the empty cell
  for (int value = 1; value <= N; value++) {
    // Check if the value is valid for the cell
    grid[row][col] = value;
    if (isValid(grid)) {
      // If the value is valid, recursively solve the rest of the grid
      if (solveSudoku(grid)) {
        return true;
      }
    }
    // If the value is not valid, reset the cell to empty
    grid[row][col] = 0;
  }

  // If no valid value was found, return false
  return false;
}

// Main function
int main() {
  // Initialize the grid
  int grid[N][N] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}};

  // Print the original grid
  printf("Original Grid:\n");
  printGrid(grid);

  // Solve the Sudoku puzzle
  if (solveSudoku(grid)) {
    // Print the solved grid
    printf("\nSolved Grid:\n");
    printGrid(grid);
  } else {
    printf("\nNo solution found.\n");
  }

  return 0;
}