//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define P_OPEN 0.5

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a cell
void open_cell(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return;
  }

  if (grid[i][j] == 1) {
    return;
  }

  grid[i][j] = 1;
}

// Close a cell
void close_cell(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return;
  }

  if (grid[i][j] == 0) {
    return;
  }

  grid[i][j] = 0;
}

// Check if a cell is open
int is_open(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }

  return grid[i][j] == 1;
}

// Check if a cell is closed
int is_closed(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 1;
  }

  return grid[i][j] == 0;
}

// Check if the grid percolates
int does_percolate() {
  // Check each column in the first row
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(0, i)) {
      // Recursively check if the cell is connected to the bottom row
      if (dfs(0, i, GRID_SIZE - 1, i)) {
        return 1;
      }
    }
  }

  return 0;
}

// Depth-first search to check if a cell is connected to the bottom row
int dfs(int i, int j, int goal_i, int goal_j) {
  if (i == goal_i && j == goal_j) {
    return 1;
  }

  // Check up
  if (is_open(i - 1, j)) {
    if (dfs(i - 1, j, goal_i, goal_j)) {
      return 1;
    }
  }

  // Check down
  if (is_open(i + 1, j)) {
    if (dfs(i + 1, j, goal_i, goal_j)) {
      return 1;
    }
  }

  // Check left
  if (is_open(i, j - 1)) {
    if (dfs(i, j - 1, goal_i, goal_j)) {
      return 1;
    }
  }

  // Check right
  if (is_open(i, j + 1)) {
    if (dfs(i, j + 1, goal_i, goal_j)) {
      return 1;
    }
  }

  return 0;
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

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Open cells randomly
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (1.0 * rand() / RAND_MAX < P_OPEN) {
        open_cell(i, j);
      }
    }
  }

  // Print the grid
  print_grid();

  // Check if the grid percolates
  if (does_percolate()) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}