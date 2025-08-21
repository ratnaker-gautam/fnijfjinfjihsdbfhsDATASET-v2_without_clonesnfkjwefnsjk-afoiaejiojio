//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 5

// Define the maximum number of iterations
#define MAX_ITERS 1000

// Define the percolation threshold
#define THRESHOLD 0.5

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to simulate percolation
void simulatePercolation(int x, int y) {
  // Calculate the random number
  int randNum = rand() % 2;

  // If the cell is not occupied and the random number is below the threshold, occupy the cell
  if (grid[x][y] == 0 && randNum < THRESHOLD) {
    grid[x][y] = 1;
  }
}

int main() {
  // Initialize the grid
  for (int x = 0; x < GRID_SIZE; x++) {
    for (int y = 0; y < GRID_SIZE; y++) {
      grid[x][y] = 0;
    }
  }

  // Simulate percolation
  for (int iter = 0; iter < MAX_ITERS; iter++) {
    for (int x = 0; x < GRID_SIZE; x++) {
      for (int y = 0; y < GRID_SIZE; y++) {
        simulatePercolation(x, y);
      }
    }
  }

  // Print the grid
  for (int x = 0; x < GRID_SIZE; x++) {
    for (int y = 0; y < GRID_SIZE; y++) {
      printf("%d ", grid[x][y]);
    }
    printf("\n");
  }

  return 0;
}