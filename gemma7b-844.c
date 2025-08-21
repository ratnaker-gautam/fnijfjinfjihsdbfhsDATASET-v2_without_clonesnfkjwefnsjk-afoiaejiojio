//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdlib.h>
#include <stdio.h>

// Define a 2D array to store the percolating grid
int **grid;

// Define the number of rows and columns in the grid
int rows, cols;

// Define the probability of a cell being wet
float prob;

// Function to simulate percolation
void simulate() {
  // Iterate over the rows and columns
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      // If the cell is wet, check its neighbors
      if (grid[r][c] == 1) {
        // If a neighbor is not wet and the probability of being wet is greater than the random number, set the neighbor to wet
        if (grid[r - 1][c] == 0 && rand() % 100 < prob) {
          grid[r - 1][c] = 1;
        }
        if (grid[r + 1][c] == 0 && rand() % 100 < prob) {
          grid[r + 1][c] = 1;
        }
        if (grid[r][c - 1] == 0 && rand() % 100 < prob) {
          grid[r][c - 1] = 1;
        }
        if (grid[r][c + 1] == 0 && rand() % 100 < prob) {
          grid[r][c + 1] = 1;
        }
      }
    }
  }
}

int main() {
  // Initialize the grid
  grid = (int **)malloc(rows * sizeof(int *));
  for (int i = 0; i < rows; i++) {
    grid[i] = (int *)malloc(cols * sizeof(int));
  }

  // Set the probability of being wet
  prob = 0.5;

  // Simulate the percolation
  simulate();

  // Print the wet cells
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      if (grid[r][c] == 1) {
        printf("%d ", grid[r][c]);
      } else {
        printf("0 ");
      }
    }
    printf("\n");
  }

  // Free the memory
  for (int i = 0; i < rows; i++) {
    free(grid[i]);
  }
  free(grid);

  return 0;
}