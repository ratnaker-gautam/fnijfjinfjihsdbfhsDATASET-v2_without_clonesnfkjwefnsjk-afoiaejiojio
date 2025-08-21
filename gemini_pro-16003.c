//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid dimensions
#define GRID_WIDTH 100
#define GRID_HEIGHT 100

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of iterations to run the simulation
#define NUM_ITERATIONS 10000

// Create a grid of cells
int grid[GRID_WIDTH][GRID_HEIGHT];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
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
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int i, int j) {
  if (i < 0 || i >= GRID_WIDTH || j < 0 || j >= GRID_HEIGHT) {
    return 0;
  }

  return grid[i][j] == 1;
}

// Check if a cell is percolating
int is_percolating(int i, int j) {
  // Check if the cell is open
  if (!is_open(i, j)) {
    return 0;
  }

  // Check if the cell is at the top of the grid
  if (i == 0) {
    return 1;
  }

  // Check if the cell is at the bottom of the grid
  if (i == GRID_WIDTH - 1) {
    return 1;
  }

  // Check if the cell is on the left side of the grid
  if (j == 0) {
    // Check if the cell to the right is percolating
    if (is_percolating(i, j + 1)) {
      return 1;
    }
  }

  // Check if the cell is on the right side of the grid
  if (j == GRID_HEIGHT - 1) {
    // Check if the cell to the left is percolating
    if (is_percolating(i, j - 1)) {
      return 1;
    }
  }

  // Check if the cell above is percolating
  if (is_percolating(i - 1, j)) {
    return 1;
  }

  // Check if the cell below is percolating
  if (is_percolating(i + 1, j)) {
    return 1;
  }

  // The cell is not percolating
  return 0;
}

// Run the percolation simulation
int run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Count the number of percolating cells
  int num_percolating = 0;

  // Iterate over the grid
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      // Check if the cell is percolating
      if (is_percolating(i, j)) {
        num_percolating++;
      }
    }
  }

  // Return the number of percolating cells
  return num_percolating;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Run the simulation multiple times
  int num_percolating_total = 0;
  for (int i = 0; i < NUM_ITERATIONS; i++) {
    num_percolating_total += run_simulation();
  }

  // Calculate the average number of percolating cells
  double avg_num_percolating = (double)num_percolating_total / (double)NUM_ITERATIONS;

  // Print the average number of percolating cells
  printf("Average number of percolating cells: %f\n", avg_num_percolating);

  return 0;
}