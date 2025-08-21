//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the grid
void init_grid(int grid[][20], int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a site at (row, col)
void open_site(int grid[][20], int row, int col, int size) {
  if (row >= 0 && row < size && col >= 0 && col < size && grid[row][col] == 0) {
    grid[row][col] = 1;

    // Recursively open adjacent sites
    open_site(grid, row - 1, col, size);
    open_site(grid, row + 1, col, size);
    open_site(grid, row, col - 1, size);
    open_site(grid, row, col + 1, size);
  }
}

// Check if the grid percolates
int check_percolation(int grid[][20], int size) {
  // Check if any site in the top row is connected to the bottom row
  for (int i = 0; i < size; i++) {
    if (grid[0][i] == 1) {
      for (int j = 0; j < size; j++) {
        if (grid[size - 1][j] == 1) {
          return 1;
        }
      }
    }
  }

  return 0;
}

// Print the grid
void print_grid(int grid[][20], int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Grid size
  int size = 20;

  // Create a grid
  int grid[size][20];

  // Initialize the grid
  init_grid(grid, size);

  // Open sites
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (rand() % 2 == 0) {
        open_site(grid, i, j, size);
      }
    }
  }

  // Print the grid
  print_grid(grid, size);

  // Check if the grid percolates
  if (check_percolation(grid, size)) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}