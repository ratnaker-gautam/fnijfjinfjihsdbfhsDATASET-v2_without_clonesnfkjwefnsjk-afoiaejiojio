//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define N 100 // Grid size

// Grid of cells
int grid[N][N];

// Function to open a cell
void open(int x, int y) {
  if (x < 0 || x >= N || y < 0 || y >= N) {
    return; // Cell is out of bounds
  }

  if (grid[x][y] == 1) {
    return; // Cell is already open
  }

  grid[x][y] = 1;
}

// Function to check if a cell is open
int is_open(int x, int y) {
  if (x < 0 || x >= N || y < 0 || y >= N) {
    return 0; // Cell is out of bounds
  }

  return grid[x][y] == 1;
}

// Function to check if a cell is part of the percolating cluster
int is_percolating(int x, int y) {
  if (!is_open(x, y)) {
    return 0; // Cell is not open
  }

  // Check if the cell is connected to the top of the grid
  if (y == 0) {
    return 1;
  }

  // Check if the cell is connected to a percolating cell below it
  if (is_percolating(x, y - 1)) {
    return 1;
  }

  // Check if the cell is connected to a percolating cell to the left or right of it
  if (is_percolating(x - 1, y) || is_percolating(x + 1, y)) {
    return 1;
  }

  return 0;
}

// Function to simulate percolation
void simulate_percolation(double p) {
  // Open cells with probability p
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if ((double)rand() / RAND_MAX < p) {
        open(i, j);
      }
    }
  }

  // Check if the grid percolates
  int percolates = 0;
  for (int i = 0; i < N; i++) {
    if (is_percolating(i, N - 1)) {
      percolates = 1;
      break;
    }
  }

  // Print the result
  if (percolates) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }
}

int main() {
  // Set the probability of opening a cell
  double p = 0.5;

  // Simulate percolation
  simulate_percolation(p);

  return 0;
}