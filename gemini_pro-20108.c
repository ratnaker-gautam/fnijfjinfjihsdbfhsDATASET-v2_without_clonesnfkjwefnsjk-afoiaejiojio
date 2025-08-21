//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define N 100
#define M 100

// Probability of a site being open
#define P 0.5

// Number of Monte Carlo simulations
#define MC 10000

// Function to generate a random grid of open and closed sites
void generate_grid(int grid[N][M]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      grid[i][j] = (rand() < P * RAND_MAX);
    }
  }
}

// Function to check if a site is open
int is_open(int grid[N][M], int i, int j) {
  return grid[i][j] == 1;
}

// Function to check if a site is on the top row
int is_top(int i) {
  return i == 0;
}

// Function to check if a site is on the bottom row
int is_bottom(int i) {
  return i == N - 1;
}

// Function to check if a site is on the left edge
int is_left(int j) {
  return j == 0;
}

// Function to check if a site is on the right edge
int is_right(int j) {
  return j == M - 1;
}

// Function to check if a site is percolating
int is_percolating(int grid[N][M]) {
  // Check if any site on the top row is open
  for (int j = 0; j < M; j++) {
    if (is_open(grid, 0, j)) {
      return 1;
    }
  }

  // Check if any site on the bottom row is open
  for (int j = 0; j < M; j++) {
    if (is_open(grid, N - 1, j)) {
      return 1;
    }
  }

  // Check if any site in the middle of the grid is open and connected to the top or bottom
  for (int i = 1; i < N - 1; i++) {
    for (int j = 0; j < M; j++) {
      if (is_open(grid, i, j)) {
        // Check if the site is connected to the top
        if (is_top(i - 1) && is_open(grid, i - 1, j)) {
          return 1;
        }

        // Check if the site is connected to the bottom
        if (is_bottom(i + 1) && is_open(grid, i + 1, j)) {
          return 1;
        }

        // Check if the site is connected to the left
        if (is_left(j - 1) && is_open(grid, i, j - 1)) {
          return 1;
        }

        // Check if the site is connected to the right
        if (is_right(j + 1) && is_open(grid, i, j + 1)) {
          return 1;
        }
      }
    }
  }

  // If no site is percolating, return 0
  return 0;
}

// Main function
int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Initialize grid
  int grid[N][M];

  // Initialize number of percolating grids
  int num_percolating = 0;

  // Run Monte Carlo simulations
  for (int i = 0; i < MC; i++) {
    // Generate a random grid
    generate_grid(grid);

    // Check if the grid is percolating
    if (is_percolating(grid)) {
      num_percolating++;
    }
  }

  // Calculate and print the probability of percolation
  double prob_percolation = (double)num_percolating / MC;
  printf("Probability of percolation: %f\n", prob_percolation);

  return 0;
}