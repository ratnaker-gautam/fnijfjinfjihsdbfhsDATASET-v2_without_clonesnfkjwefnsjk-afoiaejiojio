//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 100

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the open probability, then the cell is open
      if (r < OPEN_PROBABILITY) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Print the cell value
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int i, int j) {
  // Check if the cell is within the grid
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }

  // Check if the cell is open
  return grid[i][j] == 1;
}

// Perform a depth-first search to find a path from the top of the grid to the bottom
int dfs(int i, int j) {
  // Check if the cell is open
  if (!is_open(i, j)) {
    return 0;
  }

  // Mark the cell as visited
  grid[i][j] = -1;

  // Check if the cell is at the bottom of the grid
  if (i == GRID_SIZE - 1) {
    return 1;
  }

  // Recursively check the cells below, above, left, and right of the current cell
  return dfs(i + 1, j) || dfs(i - 1, j) || dfs(i, j + 1) || dfs(i, j - 1);
}

// Check if the grid percolates
int percolates() {
  // Perform a depth-first search starting from each cell in the top row of the grid
  for (int j = 0; j < GRID_SIZE; j++) {
    if (dfs(0, j)) {
      return 1;
    }
  }

  // If no path from the top to the bottom of the grid is found, then the grid does not percolate
  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  initialize_grid();

  // Print the grid
  printf("Grid:\n");
  print_grid();

  // Check if the grid percolates
  int percolates_flag = percolates();

  // Print the result
  if (percolates_flag) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}