//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Declare the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / RAND_MAX;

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
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is in bounds
int is_in_bounds(int i, int j) {
  return i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE;
}

// Perform a depth-first search to find all connected open cells
void dfs(int i, int j) {
  // Mark the cell as visited
  grid[i][j] = -1;

  // Check if the cell is in bounds
  if (!is_in_bounds(i, j)) {
    return;
  }

  // Check if the cell is open
  if (!is_open(i, j)) {
    return;
  }

  // Recursively call dfs on all adjacent cells
  dfs(i - 1, j);
  dfs(i + 1, j);
  dfs(i, j - 1);
  dfs(i, j + 1);
}

// Count the number of connected open cells
int count_connected_cells() {
  int count = 0;

  // Iterate over all cells in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // If the cell is open and has not been visited, then perform a dfs to find all connected open cells
      if (is_open(i, j) && grid[i][j] != -1) {
        dfs(i, j);
        count++;
      }
    }
  }

  return count;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the grid
  print_grid();

  // Count the number of connected open cells
  int num_connected_cells = count_connected_cells();

  // Print the number of connected open cells
  printf("Number of connected open cells: %d\n", num_connected_cells);

  return 0;
}