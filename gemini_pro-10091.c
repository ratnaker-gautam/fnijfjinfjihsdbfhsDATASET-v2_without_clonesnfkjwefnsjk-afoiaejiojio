//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of simulations to run
#define NUM_SIMULATIONS 100

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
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
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is closed
int is_closed(int i, int j) {
  return grid[i][j] == 0;
}

// Check if a cell is on the top edge of the grid
int is_top_edge(int i) {
  return i == 0;
}

// Check if a cell is on the bottom edge of the grid
int is_bottom_edge(int i) {
  return i == GRID_SIZE - 1;
}

// Check if a cell is on the left edge of the grid
int is_left_edge(int j) {
  return j == 0;
}

// Check if a cell is on the right edge of the grid
int is_right_edge(int j) {
  return j == GRID_SIZE - 1;
}

// Check if a cell is percolating
int is_percolating(int i, int j) {
  // If the cell is on the top edge of the grid, then it is percolating
  if (is_top_edge(i)) {
    return 1;
  }

  // If the cell is on the bottom edge of the grid, then it is percolating
  if (is_bottom_edge(i)) {
    return 1;
  }

  // If the cell is open and the cell above it is percolating, then the cell is percolating
  if (is_open(i, j) && is_percolating(i - 1, j)) {
    return 1;
  }

  // If the cell is open and the cell to the left of it is percolating, then the cell is percolating
  if (is_open(i, j) && is_percolating(i, j - 1)) {
    return 1;
  }

  // If the cell is open and the cell to the right of it is percolating, then the cell is percolating
  if (is_open(i, j) && is_percolating(i, j + 1)) {
    return 1;
  }

  // Otherwise, the cell is not percolating
  return 0;
}

// Count the number of percolating cells
int count_percolating_cells() {
  int count = 0;

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (is_percolating(i, j)) {
        count++;
      }
    }
  }

  return count;
}

// Run a simulation
void run_simulation() {
  // Initialize the grid
  init_grid();

  // Count the number of percolating cells
  int num_percolating_cells = count_percolating_cells();

  // Print the number of percolating cells
  printf("Number of percolating cells: %d\n", num_percolating_cells);
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Run the simulation multiple times
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    run_simulation();
  }

  return 0;
}