//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
  // Seed the random number generator
  srand(time(NULL));

  // Loop through the grid and set each cell to be open or closed randomly
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand() < OPEN_PROBABILITY * RAND_MAX) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Function to print the grid
void print_grid() {
  // Loop through the grid and print each cell
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int i, int j) {
  // Check if the cell is within the bounds of the grid
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }

  // Check if the cell is open
  return grid[i][j] == 1;
}

// Function to check if a cell is percolating
int is_percolating() {
  // Check if the top row of the grid is open
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, 0)) {
      // Recursively check if the cell is connected to the bottom row of the grid
      if (is_percolating_helper(i, 0)) {
        return 1;
      }
    }
  }

  // If no cells in the top row are open, then the grid is not percolating
  return 0;
}

// Function to check if a cell is connected to the bottom row of the grid
int is_percolating_helper(int i, int j) {
  // Check if the cell is within the bounds of the grid
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }

  // Check if the cell is open
  if (!is_open(i, j)) {
    return 0;
  }

  // Check if the cell is in the bottom row of the grid
  if (j == GRID_SIZE - 1) {
    return 1;
  }

  // Recursively check if the cell is connected to the bottom row of the grid
  return is_percolating_helper(i - 1, j) || is_percolating_helper(i + 1, j) || is_percolating_helper(i, j + 1);
}

// Function to run the percolation simulation
int run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Check if the grid is percolating
  return is_percolating();
}

// Main function
int main() {
  // Run the percolation simulation multiple times
  int num_percolating = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    if (run_simulation()) {
      num_percolating++;
    }
  }

  // Print the percentage of simulations that resulted in percolation
  printf("Percentage of simulations that resulted in percolation: %.2f%%\n", (float)num_percolating / NUM_SIMULATIONS * 100);

  return 0;
}