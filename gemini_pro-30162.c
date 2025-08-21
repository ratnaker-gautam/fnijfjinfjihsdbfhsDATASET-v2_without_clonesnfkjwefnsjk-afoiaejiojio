//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000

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

// Check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is in the grid
int is_in_grid(int i, int j) {
  return i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE;
}

// Check if a cell is percolating
int is_percolating() {
  // Check if there is a path of open cells from the top to the bottom of the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, 0)) {
      // Check if there is a path of open cells from the current cell to the bottom of the grid
      if (dfs(i, 0)) {
        return 1;
      }
    }
  }

  return 0;
}

// Perform a depth-first search to check if there is a path of open cells from the current cell to the bottom of the grid
int dfs(int i, int j) {
  // Mark the current cell as visited
  grid[i][j] = 2;

  // Check if the current cell is at the bottom of the grid
  if (i == GRID_SIZE - 1) {
    return 1;
  }

  // Check if there is a path of open cells from the current cell to the bottom of the grid in any of the four directions
  if (is_in_grid(i + 1, j) && is_open(i + 1, j) && dfs(i + 1, j)) {
    return 1;
  }
  if (is_in_grid(i - 1, j) && is_open(i - 1, j) && dfs(i - 1, j)) {
    return 1;
  }
  if (is_in_grid(i, j + 1) && is_open(i, j + 1) && dfs(i, j + 1)) {
    return 1;
  }
  if (is_in_grid(i, j - 1) && is_open(i, j - 1) && dfs(i, j - 1)) {
    return 1;
  }

  return 0;
}

// Run a single simulation
int run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Open cells randomly
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if ((double)rand() / RAND_MAX < OPEN_PROBABILITY) {
        open_cell(i, j);
      }
    }
  }

  // Check if the grid is percolating
  return is_percolating();
}

// Run multiple simulations and calculate the average percolation probability
double run_multiple_simulations() {
  int num_percolating = 0;

  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    if (run_simulation()) {
      num_percolating++;
    }
  }

  return (double)num_percolating / NUM_SIMULATIONS;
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

int main() {
  // Set the random seed
  srand(time(NULL));

  // Run multiple simulations and calculate the average percolation probability
  double percolation_probability = run_multiple_simulations();

  // Print the percolation probability
  printf("Percolation probability: %.2f%%\n", percolation_probability * 100);

  return 0;
}