//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the number of simulations
#define NUM_SIMULATIONS 100

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a cell
void open_cell(int i, int j) {
  grid[i][j] = 1;
}

// Close a cell
void close_cell(int i, int j) {
  grid[i][j] = 0;
}

// Check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is closed
int is_closed(int i, int j) {
  return grid[i][j] == 0;
}

// Check if a cell is on the left edge of the grid
int is_left_edge(int i) {
  return i == 0;
}

// Check if a cell is on the right edge of the grid
int is_right_edge(int i) {
  return i == GRID_SIZE - 1;
}

// Check if a cell is on the top edge of the grid
int is_top_edge(int j) {
  return j == 0;
}

// Check if a cell is on the bottom edge of the grid
int is_bottom_edge(int j) {
  return j == GRID_SIZE - 1;
}

// Get a random number between 0 and 1
double get_random_number() {
  return (double)rand() / (double)RAND_MAX;
}

// Simulate a percolation experiment
int simulate_percolation() {
  // Initialize the grid
  initialize_grid();

  // Open cells randomly
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (get_random_number() < OPEN_PROBABILITY) {
        open_cell(i, j);
      }
    }
  }

  // Check if the grid percolates
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, 0)) {
      // Check if the cell is connected to the bottom edge
      for (int j = 0; j < GRID_SIZE; j++) {
        if (is_open(i, j) && is_bottom_edge(j)) {
          return 1;
        }
      }
    }
  }

  // The grid does not percolate
  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Run the simulations
  int num_percolations = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    if (simulate_percolation()) {
      num_percolations++;
    }
  }

  // Print the results
  printf("Number of percolations: %d\n", num_percolations);
  printf("Percolation probability: %f\n", (double)num_percolations / (double)NUM_SIMULATIONS);

  return 0;
}