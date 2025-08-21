//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define N 9

// A utility function to print the Sudoku grid
void printGrid(int grid[N][N]) {
  for (int row = 0; row < N; row++) {
    for (int col = 0; col < N; col++) {
      printf("%d ", grid[row][col]);
    }
    printf("\n");
  }
}

// A recursive function to solve the Sudoku puzzle
int solveSudoku(int grid[N][N]) {
  int row, col;

  // If there is no unassigned location, we are done
  if (!findUnassignedLocation(grid, &row, &col)) {
    return 1;
  }

  // Consider digits 1 to 9
  for (int num = 1; num <= N; num++) {
    // If the number is safe to place in the cell
    if (isSafe(grid, row, col, num)) {
      // Place the number in the cell
      grid[row][col] = num;

      // Recursively solve the puzzle
      if (solveSudoku(grid)) {
        return 1;
      }

      // If the recursively solved puzzle is not valid,
      // backtrack and try with a different value
      grid[row][col] = 0;
    }
  }

  // If none of the digits from 1 to 9 work, return false
  return 0;
}

// A utility function to find an unassigned location in the grid
int findUnassignedLocation(int grid[N][N], int *row, int *col) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        *row = i;
        *col = j;
        return 1;
      }
    }
  }

  return 0;
}

// A utility function to check if it is safe to place the number
// 'num' in the cell (row, col)
int isSafe(int grid[N][N], int row, int col, int num) {
  // Check if the number is already present in the row
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the column
  for (int i = 0; i < N; i++) {
    if (grid[i][col] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the 3x3 subgrid
  int startRow = row - (row % 3);
  int startCol = col - (col % 3);
  for (int i = startRow; i < startRow + 3; i++) {
    for (int j = startCol; j < startCol + 3; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  // If the number is safe to place, return true
  return 1;
}

// Driver code
int main() {
  // The Sudoku puzzle to be solved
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

  // Print the unsolved Sudoku puzzle
  printf("Unsolved Sudoku puzzle:\n");
  printGrid(grid);

  // Solve the Sudoku puzzle
  if (solveSudoku(grid)) {
    // Print the solved Sudoku puzzle
    printf("\nSolved Sudoku puzzle:\n");
    printGrid(grid);
  } else {
    printf("\nNo solution found.");
  }

  return 0;
}