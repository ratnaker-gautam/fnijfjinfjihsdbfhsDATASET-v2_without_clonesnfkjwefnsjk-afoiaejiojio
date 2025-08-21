//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of iterations to run the simulation
#define ITERATIONS 1000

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

// Count the number of open cells in a row
int count_open_cells_in_row(int i) {
  int count = 0;
  for (int j = 0; j < GRID_SIZE; j++) {
    if (is_open(i, j)) {
      count++;
    }
  }
  return count;
}

// Count the number of open cells in a column
int count_open_cells_in_column(int j) {
  int count = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, j)) {
      count++;
    }
  }
  return count;
}

// Check if there is a path from the top to the bottom of the grid
int is_percolating() {
  // Check if there is at least one open cell in each row
  for (int i = 0; i < GRID_SIZE; i++) {
    if (count_open_cells_in_row(i) == 0) {
      return 0;
    }
  }

  // Check if there is at least one open cell in each column
  for (int j = 0; j < GRID_SIZE; j++) {
    if (count_open_cells_in_column(j) == 0) {
      return 0;
    }
  }

  // If all the rows and columns have at least one open cell, then the grid is percolating
  return 1;
}

// Run the percolation simulation
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  // Run the simulation
  int count = 0;
  for (int i = 0; i < ITERATIONS; i++) {
    // Check if the grid is percolating
    if (is_percolating()) {
      count++;
    }
  }

  // Print the final grid
  printf("Final grid:\n");
  print_grid();

  // Print the number of times the grid percolated
  printf("The grid percolated %d times out of %d iterations.\n", count, ITERATIONS);

  return 0;
}