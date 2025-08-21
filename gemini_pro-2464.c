//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define P_THRESHOLD 0.5

// Grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Function to open a cell
void open_cell(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return;
  }
  if (grid[i][j] == 1) {
    return;
  }
  grid[i][j] = 1;
}

// Function to check if a cell is open
int is_open(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }
  return grid[i][j] == 1;
}

// Function to check if a cell is percolated
int is_percolated() {
  // Check if any cell in the top row is open
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, 0)) {
      return 1;
    }
  }

  // Check if any cell in the bottom row is open
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, GRID_SIZE - 1)) {
      return 1;
    }
  }

  return 0;
}

// Function to simulate percolation
void simulate_percolation() {
  // Initialize the grid
  init_grid();

  // Open cells randomly until the grid percolates
  while (!is_percolated()) {
    // Get a random cell
    int i = rand() % GRID_SIZE;
    int j = rand() % GRID_SIZE;

    // Open the cell
    open_cell(i, j);
  }
}

// Function to print the grid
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

  // Simulate percolation
  simulate_percolation();

  // Print the grid
  print_grid();

  return 0;
}