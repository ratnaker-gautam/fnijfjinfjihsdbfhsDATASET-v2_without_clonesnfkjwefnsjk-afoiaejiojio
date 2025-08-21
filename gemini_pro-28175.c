//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

// Function to print the sudoku puzzle
void printSudoku(int grid[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if the given number is safe to put in the given cell
int isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
  // Check row and column for the number
  for (int i = 0; i < SIZE; i++) {
    if (grid[row][i] == num || grid[i][col] == num) {
      return 0;
    }
  }

  // Check the 3x3 subgrid for the number
  int startRow = row - row % 3;
  int startCol = col - col % 3;
  for (int i = startRow; i < startRow + 3; i++) {
    for (int j = startCol; j < startCol + 3; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}

// Function to solve the sudoku puzzle using backtracking
int solveSudoku(int grid[SIZE][SIZE]) {
  int row, col;

  // Find an empty cell
  for (row = 0; row < SIZE; row++) {
    for (col = 0; col < SIZE; col++) {
      if (grid[row][col] == 0) {
        goto found;
      }
    }
  }

found:

  // If there is no empty cell, the puzzle is solved
  if (row == SIZE && col == SIZE) {
    return 1;
  }

  // Try all possible numbers in the empty cell
  for (int num = 1; num <= SIZE; num++) {
    if (isSafe(grid, row, col, num)) {
      grid[row][col] = num;

      // Recursively solve the puzzle
      if (solveSudoku(grid)) {
        return 1;
      }

      // If the recursive call fails, reset the cell to 0
      grid[row][col] = 0;
    }
  }

  // If no possible number is found, the puzzle is not solvable
  return 0;
}

// Generate a random sudoku puzzle
void generateSudoku(int grid[SIZE][SIZE]) {
  srand(time(NULL));

  // Fill the grid with random numbers
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      grid[i][j] = rand() % 10;
    }
  }

  // Solve the puzzle using backtracking
  solveSudoku(grid);
}

int main() {
  int grid[SIZE][SIZE] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  // Generate a random sudoku puzzle
  generateSudoku(grid);

  // Print the solved puzzle
  printSudoku(grid);

  return 0;
}