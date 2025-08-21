//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdlib.h>
#include <time.h>

// Define the size of the percolating grid
#define GRID_SIZE 10

// Define the number of iterations
#define ITERATIONS 1000

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to simulate percolation
void simulate_percolation() {
  // Randomly assign a probability for each cell to be open
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Iterate over the number of iterations
  for (int k = 0; k < ITERATIONS; k++) {
    // For each cell, check if it is open and if its neighbors are open
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        if (grid[i][j] == 1) {
          int num_open_neighbors = 0;
          if (grid[i-1][j] == 1) num_open_neighbors++;
          if (grid[i+1][j] == 1) num_open_neighbors++;
          if (grid[i][j-1] == 1) num_open_neighbors++;
          if (grid[i][j+1] == 1) num_open_neighbors++;

          // If the number of open neighbors is greater than the threshold, the cell becomes open
          if (num_open_neighbors > 1) {
            grid[i][j] = 1;
          }
        }
      }
    }
  }
}

int main() {
  // Simulate percolation
  simulate_percolation();

  // Print the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}