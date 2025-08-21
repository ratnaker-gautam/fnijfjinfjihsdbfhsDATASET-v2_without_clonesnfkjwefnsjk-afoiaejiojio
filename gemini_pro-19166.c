//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Generate a random number between 0 and 1
#define RAND01 ((double)rand() / RAND_MAX)

// Size of the grid
#define GRID_SIZE 10

// Number of iterations
#define ITERATIONS 1000

// Probability of a site being open
#define P_OPEN 0.5

// Grid of sites
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = RAND01 < P_OPEN;
    }
  }
}

// Function to check if a site is open
int is_open(int x, int y) {
  return grid[x][y];
}

// Function to check if a site is on the left border
int is_left_border(int x) {
  return x == 0;
}

// Function to check if a site is on the right border
int is_right_border(int x) {
  return x == GRID_SIZE - 1;
}

// Function to check if a site is on the top border
int is_top_border(int y) {
  return y == 0;
}

// Function to check if a site is on the bottom border
int is_bottom_border(int y) {
  return y == GRID_SIZE - 1;
}

// Function to check if a site is percolating
int is_percolating(int x, int y) {
  // If the site is on the top border, it is percolating
  if (is_top_border(y)) {
    return 1;
  }

  // If the site is not open, it is not percolating
  if (!is_open(x, y)) {
    return 0;
  }

  // If the site is on the left border, check if the site below is percolating
  if (is_left_border(x)) {
    return is_percolating(x, y + 1);
  }

  // If the site is on the right border, check if the site below is percolating
  if (is_right_border(x)) {
    return is_percolating(x, y + 1);
  }

  // If the site is not on a border, check if any of the neighboring sites are percolating
  return is_percolating(x - 1, y) || is_percolating(x + 1, y) || is_percolating(x, y + 1);
}

// Function to simulate percolation
void simulate_percolation() {
  // Initialize the grid
  init_grid();

  // Iterate over the grid
  for (int i = 0; i < ITERATIONS; i++) {
    // Choose a random site
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;

    // If the site is open, check if it is percolating
    if (is_open(x, y)) {
      if (is_percolating(x, y)) {
        printf("Percolation occurred at (%d, %d)\n", x, y);
        break;
      }
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate percolation
  simulate_percolation();

  return 0;
}