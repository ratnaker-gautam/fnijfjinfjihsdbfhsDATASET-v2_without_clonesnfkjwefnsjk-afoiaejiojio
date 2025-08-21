//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a cell being open
#define P_OPEN 0.5

// Define the grid
bool grid[GRID_WIDTH][GRID_HEIGHT];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid[i][j] = (double)rand() / RAND_MAX < P_OPEN;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      printf("%c", grid[i][j] ? '#' : '.');
    }
    printf("\n");
  }
}

// Function to check if a cell is open
bool is_open(int x, int y) {
  return grid[x][y];
}

// Function to check if a cell is in bounds
bool is_in_bounds(int x, int y) {
  return x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT;
}

// Function to perform a depth-first search starting from (x, y)
void dfs(int x, int y) {
  // Mark the cell as visited
  grid[x][y] = true;

  // Recursively visit all adjacent cells
  if (is_in_bounds(x-1, y) && is_open(x-1, y)) { dfs(x-1, y); }
  if (is_in_bounds(x+1, y) && is_open(x+1, y)) { dfs(x+1, y); }
  if (is_in_bounds(x, y-1) && is_open(x, y-1)) { dfs(x, y-1); }
  if (is_in_bounds(x, y+1) && is_open(x, y+1)) { dfs(x, y+1); }
}

// Function to check if the grid percolates
bool percolates() {
  // Perform a depth-first search starting from the top row
  for (int i = 0; i < GRID_WIDTH; i++) {
    if (is_open(i, 0)) { dfs(i, 0); }
  }

  // Check if any of the cells in the bottom row were visited
  for (int i = 0; i < GRID_WIDTH; i++) {
    if (grid[i][GRID_HEIGHT-1]) { return true; }
  }

  // No path from top to bottom found
  return false;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the grid
  print_grid();

  // Check if the grid percolates
  if (percolates()) {
    printf("The grid percolates!\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}