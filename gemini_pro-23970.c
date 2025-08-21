//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the Sudoku grid
#define GRID_SIZE 9

// Define the possible values for each cell
#define POSSIBLE_VALUES "123456789"

// Define the number of possible values for each cell
#define NUM_POSSIBLE_VALUES 9

// Define the number of rows in each block
#define BLOCK_SIZE 3

// Define the number of columns in each block
#define BLOCK_SIZE 3

// Define the number of blocks in each row
#define BLOCKS_PER_ROW 3

// Define the number of blocks in each column
#define BLOCKS_PER_COLUMN 3

// Define the number of blocks in the grid
#define NUM_BLOCKS 9

// Define the data structure for the Sudoku grid
struct SudokuGrid {
  int grid[GRID_SIZE][GRID_SIZE];
  int possibleValues[GRID_SIZE][GRID_SIZE][NUM_POSSIBLE_VALUES];
};

// Initialize the Sudoku grid with all possible values
void initializeGrid(struct SudokuGrid *grid) {
  for (int row = 0; row < GRID_SIZE; row++) {
    for (int col = 0; col < GRID_SIZE; col++) {
      grid->grid[row][col] = 0;
      for (int i = 0; i < NUM_POSSIBLE_VALUES; i++) {
        grid->possibleValues[row][col][i] = 1;
      }
    }
  }
}

// Print the Sudoku grid
void printGrid(struct SudokuGrid *grid) {
  for (int row = 0; row < GRID_SIZE; row++) {
    for (int col = 0; col < GRID_SIZE; col++) {
      printf("%d ", grid->grid[row][col]);
    }
    printf("\n");
  }
}

// Check if a value is possible for a cell
int isPossibleValue(struct SudokuGrid *grid, int row, int col, int value) {
  // Check if the value is already in the row
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid->grid[row][i] == value) {
      return 0;
    }
  }

  // Check if the value is already in the column
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid->grid[i][col] == value) {
      return 0;
    }
  }

  // Check if the value is already in the block
  int blockRow = row / BLOCK_SIZE;
  int blockCol = col / BLOCK_SIZE;
  for (int i = blockRow * BLOCK_SIZE; i < blockRow * BLOCK_SIZE + BLOCK_SIZE; i++) {
    for (int j = blockCol * BLOCK_SIZE; j < blockCol * BLOCK_SIZE + BLOCK_SIZE; j++) {
      if (grid->grid[i][j] == value) {
        return 0;
      }
    }
  }

  return 1;
}

// Solve the Sudoku grid using backtracking
int solveGrid(struct SudokuGrid *grid) {
  // Find the first empty cell
  int row, col;

  // If we can't find an empty cell, then the grid is solved
  if (!getEmptyCell(grid, &row, &col)) {
    return 1;
  }

  // Loop through the possible values for the empty cell
  for (int i = 0; i < NUM_POSSIBLE_VALUES; i++) {
    int value = POSSIBLE_VALUES[i];

    // If the value is possible, then set it as the value for the empty cell
    if (isPossibleValue(grid, row, col, value)) {
      grid->grid[row][col] = value;

      // Recursively solve the grid
      if (solveGrid(grid)) {
        return 1;
      }

      // If the recursive call fails, then reset the value for the empty cell to 0
      grid->grid[row][col] = 0;
    }
  }

  // If we have tried all possible values for the empty cell, then there is no solution
  return 0;
}

// Get the first empty cell in the grid
int getEmptyCell(struct SudokuGrid *grid, int *row, int *col) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid->grid[i][j] == 0) {
        *row = i;
        *col = j;
        return 1;
      }
    }
  }

  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a Sudoku grid
  struct SudokuGrid grid;

  // Initialize the grid with all possible values
  initializeGrid(&grid);

  // Print the initial grid
  printf("Initial grid:\n");
  printGrid(&grid);

  // Solve the grid
  if (solveGrid(&grid)) {
    // Print the solved grid
    printf("Solved grid:\n");
    printGrid(&grid);
  } else {
    // No solution found
    printf("No solution found\n");
  }

  return 0;
}