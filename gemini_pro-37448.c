//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 100

// Define the probability of a site being open
#define P 0.5

// Initialize the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to generate a random grid
void generate_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() < P * RAND_MAX);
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

// Function to check if a site is open
int is_open(int i, int j) {
  return grid[i][j];
}

// Function to check if two sites are connected
int is_connected(int i1, int j1, int i2, int j2) {
  // Check if the two sites are in the same row or column
  if (i1 == i2 || j1 == j2) {
    // Check if the sites are open
    if (is_open(i1, j1) && is_open(i2, j2)) {
      return 1;
    }
  }
  return 0;
}

// Function to check if the grid percolates
int does_percolate() {
  // Check if the top row is connected to the bottom row
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(0, i) && is_connected(0, i, GRID_SIZE - 1, i)) {
      return 1;
    }
  }
  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random grid
  generate_grid();

  // Print the grid
  print_grid();

  // Check if the grid percolates
  int percolates = does_percolate();

  // Print the result
  printf("The grid %s percolate.\n", percolates ? "does" : "does not");

  return 0;
}