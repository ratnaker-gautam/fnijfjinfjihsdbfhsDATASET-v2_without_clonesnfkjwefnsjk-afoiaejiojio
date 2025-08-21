//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a cell being open
#define PROBABILITY 0.5

// Define the number of simulations to run
#define NUM_SIMULATIONS 100

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() < (RAND_MAX * PROBABILITY)) ? 1 : 0;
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

// Check if a cell is percolated
int is_percolated(int i, int j) {
  // Check if the cell is open
  if (!is_open(i, j)) {
    return 0;
  }

  // Check if the cell is in the top row
  if (i == 0) {
    return 1;
  }

  // Check if the cell is in the bottom row
  if (i == GRID_SIZE - 1) {
    return 1;
  }

  // Check if the cell is in the leftmost column
  if (j == 0) {
    return is_percolated(i, j + 1);
  }

  // Check if the cell is in the rightmost column
  if (j == GRID_SIZE - 1) {
    return is_percolated(i, j - 1);
  }

  // Check if the cell is percolated in any of the four directions
  return is_percolated(i - 1, j) || is_percolated(i + 1, j) || is_percolated(i, j + 1) || is_percolated(i, j - 1);
}

// Run a single simulation
int run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Check if the grid is percolated
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (is_percolated(i, j)) {
        return 1;
      }
    }
  }

  // The grid is not percolated
  return 0;
}

// Run multiple simulations
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Run the simulations
  int num_percolated = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    num_percolated += run_simulation();
  }

  // Print the results
  printf("Number of percolated grids: %d\n", num_percolated);
  printf("Probability of percolation: %f\n", (float)num_percolated / NUM_SIMULATIONS);

  return 0;
}