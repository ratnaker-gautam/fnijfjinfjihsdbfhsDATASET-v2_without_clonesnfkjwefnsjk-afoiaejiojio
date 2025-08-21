//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the grid size
#define N 100

// Define the probability of a cell being open
#define P 0.5

// Define the number of simulations to run
#define M 1000

// Create the grid
int grid[N][N];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is connected to the top of the grid
int is_connected_to_top(int i, int j) {
  if (i == 0) {
    return 1;
  } else {
    return is_open(i, j) && is_connected_to_top(i - 1, j);
  }
}

// Check if a cell is connected to the bottom of the grid
int is_connected_to_bottom(int i, int j) {
  if (i == N - 1) {
    return 1;
  } else {
    return is_open(i, j) && is_connected_to_bottom(i + 1, j);
  }
}

// Check if a cell is percolating
int is_percolating(int i, int j) {
  return is_connected_to_top(i, j) && is_connected_to_bottom(i, j);
}

// Count the number of percolating cells
int count_percolating_cells() {
  int count = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (is_percolating(i, j)) {
        count++;
      }
    }
  }
  return count;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the grid
  print_grid();

  // Count the number of percolating cells
  int count = count_percolating_cells();

  // Print the number of percolating cells
  printf("Number of percolating cells: %d\n", count);

  return 0;
}