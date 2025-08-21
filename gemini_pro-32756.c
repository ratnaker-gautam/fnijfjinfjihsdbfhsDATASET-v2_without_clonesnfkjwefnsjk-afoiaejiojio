//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100

// Initialize the grid with all cells closed
int grid[GRID_SIZE][GRID_SIZE];

// Function to open a cell and recursively open its neighbors
void open_cell(int x, int y) {
  // Check if the cell is already open
  if (grid[x][y] == 0) {
    // Open the cell
    grid[x][y] = 1;

    // Recursively open the neighbors
    if (x > 0) open_cell(x - 1, y);
    if (x < GRID_SIZE - 1) open_cell(x + 1, y);
    if (y > 0) open_cell(x, y - 1);
    if (y < GRID_SIZE - 1) open_cell(x, y + 1);
  }
}

// Function to check if there is a path from the top to the bottom
int check_percolation() {
  // Iterate over the top row
  for (int i = 0; i < GRID_SIZE; i++) {
    // If the cell is open, recursively check its neighbors
    if (grid[i][0] == 1) {
      if (check_percolation_helper(i, 0)) {
        return 1;
      }
    }
  }

  // No path found
  return 0;
}

// Recursive helper function to check if there is a path from the top to the bottom
int check_percolation_helper(int x, int y) {
  // Check if the cell is open
  if (grid[x][y] == 0) {
    // No path found
    return 0;
  }

  // Check if we have reached the bottom
  if (y == GRID_SIZE - 1) {
    // Path found
    return 1;
  }

  // Recursively check the neighbors
  if (check_percolation_helper(x - 1, y)) {
    return 1;
  }
  if (check_percolation_helper(x + 1, y)) {
    return 1;
  }
  if (check_percolation_helper(x, y + 1)) {
    return 1;
  }

  // No path found
  return 0;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Open a random number of cells
  for (int i = 0; i < GRID_SIZE * GRID_SIZE / 2; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    open_cell(x, y);
  }

  // Check if there is a path from the top to the bottom
  if (check_percolation()) {
    printf("There is a path from the top to the bottom!\n");
  } else {
    printf("There is no path from the top to the bottom.\n");
  }

  return 0;
}