//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

// Initialize the grid with all cells closed
int grid[GRID_SIZE][GRID_SIZE];

// Function to open a cell at the given coordinates
void open_cell(int x, int y) {
  if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
    return;  // Ignore cells outside the grid
  }

  if (grid[x][y] == 1) {
    return;  // Ignore cells that are already open
  }

  grid[x][y] = 1;
}

// Function to check if a cell is open
int is_open(int x, int y) {
  if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
    return 0;  // Return 0 for cells outside the grid
  }

  return grid[x][y] == 1;
}

// Function to check if there is a path of open cells from the top to the bottom of the grid
int has_percolated() {
  // Check each column from the top to the bottom
  for (int x = 0; x < GRID_SIZE; x++) {
    // If the top cell is open, check if there is a path of open cells to the bottom
    if (is_open(x, 0)) {
      for (int y = 1; y < GRID_SIZE; y++) {
        if (!is_open(x, y)) {
          break;  // If there is a closed cell, there is no path
        }
      }

      // If there is a path to the bottom, return true
      if (is_open(x, GRID_SIZE - 1)) {
        return 1;
      }
    }
  }

  // If no path is found, return false
  return 0;
}

// Function to print the grid
void print_grid() {
  for (int y = 0; y < GRID_SIZE; y++) {
    for (int x = 0; x < GRID_SIZE; x++) {
      printf("%d ", grid[x][y]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Open a random number of cells
  int num_cells = (rand() % (GRID_SIZE * GRID_SIZE)) + 1;
  for (int i = 0; i < num_cells; i++) {
    open_cell(rand() % GRID_SIZE, rand() % GRID_SIZE);
  }

  // Check if the grid has percolated
  if (has_percolated()) {
    printf("The grid has percolated!\n");
  } else {
    printf("The grid has not percolated.\n");
  }

  // Print the grid
  print_grid();

  return 0;
}