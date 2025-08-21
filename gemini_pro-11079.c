//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define P 0.5

// Grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
    }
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

// Function to check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Function to check if a cell is in bounds
int is_in_bounds(int i, int j) {
  return i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE;
}

// Function to check if a cell is connected to the top
int is_connected_to_top(int i, int j) {
  if (!is_open(i, j)) {
    return 0;
  }

  if (i == 0) {
    return 1;
  }

  return is_connected_to_top(i - 1, j);
}

// Function to check if a cell is connected to the bottom
int is_connected_to_bottom(int i, int j) {
  if (!is_open(i, j)) {
    return 0;
  }

  if (i == GRID_SIZE - 1) {
    return 1;
  }

  return is_connected_to_bottom(i + 1, j);
}

// Function to check if the grid percolates
int does_percolate() {
  for (int j = 0; j < GRID_SIZE; j++) {
    if (is_connected_to_top(0, j) && is_connected_to_bottom(GRID_SIZE - 1, j)) {
      return 1;
    }
  }

  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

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