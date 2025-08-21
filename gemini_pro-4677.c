//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the grid
#define SIZE 20

// Define the probability of a cell being open
#define PROBABILITY 0.5

// Define the number of simulations to run
#define SIMULATIONS 1000

// Create a grid of cells
bool grid[SIZE][SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      grid[i][j] = (rand() % 100) < PROBABILITY * 100;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
bool is_open(int i, int j) {
  return grid[i][j];
}

// Check if a cell is connected to the top of the grid
bool is_connected_to_top(int i, int j) {
  if (i == 0) {
    return true;
  }
  return is_open(i - 1, j) && is_connected_to_top(i - 1, j);
}

// Check if a cell is connected to the bottom of the grid
bool is_connected_to_bottom(int i, int j) {
  if (i == SIZE - 1) {
    return true;
  }
  return is_open(i + 1, j) && is_connected_to_bottom(i + 1, j);
}

// Check if the grid percolates
bool percolates() {
  for (int i = 0; i < SIZE; i++) {
    if (is_connected_to_top(i, 0) && is_connected_to_bottom(i, SIZE - 1)) {
      return true;
    }
  }
  return false;
}

// Run a simulation
int run_simulation() {
  initialize_grid();
  return percolates();
}

// Main function
int main() {
  int num_percolating = 0;

  for (int i = 0; i < SIMULATIONS; i++) {
    num_percolating += run_simulation();
  }

  printf("The probability of percolation is %f\n", (double)num_percolating / SIMULATIONS);
  return 0;
}