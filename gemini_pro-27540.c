//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Grid of cells
int grid[SIZE][SIZE];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Function to open a cell
void open_cell(int i, int j) {
  grid[i][j] = 1;
}

// Function to check if a cell is percolated
int is_percolated() {
  // Check if there is a path from the top to the bottom of the grid
  for (int i = 0; i < SIZE; i++) {
    if (is_open(i, 0)) {
      // Recursively check if the cell below is open
      if (is_percolated_helper(i, 1)) {
        return 1;
      }
    }
  }

  // No path from top to bottom
  return 0;
}

// Helper function to recursively check if a cell is percolated
int is_percolated_helper(int i, int j) {
  // Check if the cell is out of bounds
  if (i < 0 || i >= SIZE || j < 0 || j >= SIZE) {
    return 0;
  }

  // Check if the cell is open
  if (!is_open(i, j)) {
    return 0;
  }

  // Check if the cell below is open
  if (is_open(i, j + 1)) {
    return is_percolated_helper(i, j + 1);
  }

  // No path from the top to the bottom
  return 0;
}

// Main function
int main() {
  // Initialize the grid
  init_grid();

  // Seed the random number generator
  srand(time(NULL));

  // Open some cells randomly
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (rand() % 2 == 0) {
        open_cell(i, j);
      }
    }
  }

  // Print the grid
  print_grid();

  // Check if the grid is percolated
  if (is_percolated()) {
    printf("The grid is percolated.\n");
  } else {
    printf("The grid is not percolated.\n");
  }

  return 0;
}