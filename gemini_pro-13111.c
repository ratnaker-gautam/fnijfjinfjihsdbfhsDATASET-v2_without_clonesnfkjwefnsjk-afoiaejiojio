//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Grid size
#define P 0.5 // Probability of a site being open

// Create a grid of size N x N
int grid[N][N];

// Initialize the grid with random values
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

// Check if a site is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Recursively check if a site is connected to the top of the grid
int is_connected_to_top(int i, int j) {
  // If we are at the top of the grid, we are connected
  if (i == 0) {
    return 1;
  }
  // If the site is not open, it is not connected
  if (!is_open(i, j)) {
    return 0;
  }

  // Recursively check the site above
  return is_connected_to_top(i - 1, j);
}

// Check if the system percolates
int does_percolate() {
  // Check if any site in the bottom row is connected to the top
  for (int i = 0; i < N; i++) {
    if (is_connected_to_top(N - 1, i)) {
      return 1;
    }
  }
  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the grid
  printf("Initial grid:\n");
  print_grid();

  // Check if the system percolates
  if (does_percolate()) {
    printf("The system percolates.\n");
  } else {
    printf("The system does not percolate.\n");
  }

  return 0;
}