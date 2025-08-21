//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100  // Size of the grid

// Declare the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
  // Loop through each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Set the cell to 0 (not open)
      grid[i][j] = 0;
    }
  }
}

// Function to open a cell
void open_cell(int x, int y) {
  // Check if the cell is already open
  if (grid[x][y] == 1) {
    return;
  }

  // Set the cell to 1 (open)
  grid[x][y] = 1;

  // Check if the cell is connected to any other open cells
  if (x > 0 && grid[x - 1][y] == 1) {
    // Connect the cell to the open cell above it
    grid[x - 1][y] = 2;
  }
  if (y > 0 && grid[x][y - 1] == 1) {
    // Connect the cell to the open cell to the left of it
    grid[x][y - 1] = 2;
  }
  if (x < GRID_SIZE - 1 && grid[x + 1][y] == 1) {
    // Connect the cell to the open cell below it
    grid[x + 1][y] = 2;
  }
  if (y < GRID_SIZE - 1 && grid[x][y + 1] == 1) {
    // Connect the cell to the open cell to the right of it
    grid[x][y + 1] = 2;
  }
}

// Function to check if the grid percolates
int percolates() {
  // Loop through each cell in the bottom row of the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    // If the cell is open, then the grid percolates
    if (grid[GRID_SIZE - 1][i] == 1) {
      return 1;
    }
  }

  // The grid does not percolate
  return 0;
}

// Function to print the grid
void print_grid() {
  // Loop through each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Print the cell
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the grid
  init_grid();

  // Open a random number of cells
  srand(time(NULL));
  int num_cells = rand() % (GRID_SIZE * GRID_SIZE);
  for (int i = 0; i < num_cells; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    open_cell(x, y);
  }

  // Print the grid
  print_grid();

  // Check if the grid percolates
  int does_percolate = percolates();
  if (does_percolate) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}