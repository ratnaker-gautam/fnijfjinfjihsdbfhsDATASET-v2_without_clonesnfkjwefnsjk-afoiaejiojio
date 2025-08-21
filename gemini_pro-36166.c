//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH  10
#define GRID_HEIGHT 10

// Simulation parameters
#define PROBABILITY_OF_OPEN_CELL 0.5
#define NUMBER_OF_SIMULATIONS 1000

// Cell states
#define CLOSED_CELL  0
#define OPEN_CELL    1
#define PERCOLATED_CELL 2

// Grid of cells
int grid[GRID_HEIGHT][GRID_WIDTH];

// Function to initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_HEIGHT; i++) {
    for (int j = 0; j < GRID_WIDTH; j++) {
      grid[i][j] = CLOSED_CELL;
    }
  }
}

// Function to open a cell
void open_cell(int i, int j) {
  if (i >= 0 && i < GRID_HEIGHT && j >= 0 && j < GRID_WIDTH && grid[i][j] == CLOSED_CELL) {
    grid[i][j] = OPEN_CELL;
  }
}

// Function to check if a cell is open
int is_open_cell(int i, int j) {
  return grid[i][j] == OPEN_CELL;
}

// Function to check if a cell is percolated
int is_percolated_cell(int i, int j) {
  return grid[i][j] == PERCOLATED_CELL;
}

// Function to check if the grid percolates
int does_grid_percolate() {
  // Check if the top row of cells is open
  for (int j = 0; j < GRID_WIDTH; j++) {
    if (is_open_cell(0, j)) {
      // Recursively check if the cell below is open or percolated
      if (does_cell_percolate(1, j)) {
        return 1;
      }
    }
  }

  // The grid does not percolate
  return 0;
}

// Function to check if a cell percolates
int does_cell_percolate(int i, int j) {
  // Check if the cell is open or percolated
  if (is_open_cell(i, j) || is_percolated_cell(i, j)) {
    // Recursively check if the cell below is open or percolated
    if (does_cell_percolate(i + 1, j)) {
      // The cell percolates
      grid[i][j] = PERCOLATED_CELL;
      return 1;
    }

    // Recursively check if the cell to the left is open or percolated
    if (does_cell_percolate(i, j - 1)) {
      // The cell percolates
      grid[i][j] = PERCOLATED_CELL;
      return 1;
    }

    // Recursively check if the cell to the right is open or percolated
    if (does_cell_percolate(i, j + 1)) {
      // The cell percolates
      grid[i][j] = PERCOLATED_CELL;
      return 1;
    }
  }

  // The cell does not percolate
  return 0;
}

// Function to run a simulation
int run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Open cells randomly
  for (int i = 0; i < GRID_HEIGHT; i++) {
    for (int j = 0; j < GRID_WIDTH; j++) {
      if ((double)rand() / RAND_MAX < PROBABILITY_OF_OPEN_CELL) {
        open_cell(i, j);
      }
    }
  }

  // Check if the grid percolates
  return does_grid_percolate();
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Run the simulation multiple times
  int number_of_percolating_grids = 0;
  for (int i = 0; i < NUMBER_OF_SIMULATIONS; i++) {
    number_of_percolating_grids += run_simulation();
  }

  // Calculate the probability of percolation
  double probability_of_percolation = (double)number_of_percolating_grids / NUMBER_OF_SIMULATIONS;

  // Print the probability of percolation
  printf("The probability of percolation is: %f\n", probability_of_percolation);

  return 0;
}