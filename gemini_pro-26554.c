//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define PROB_OPEN 0.5

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to generate a random grid
void generate_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if ((double)rand() / RAND_MAX < PROB_OPEN) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Function to check if a cell is on the top edge
int is_top_edge(int i) {
  return i == 0;
}

// Function to check if a cell is on the bottom edge
int is_bottom_edge(int i) {
  return i == GRID_SIZE - 1;
}

// Function to check if a cell is on the left edge
int is_left_edge(int j) {
  return j == 0;
}

// Function to check if a cell is on the right edge
int is_right_edge(int j) {
  return j == GRID_SIZE - 1;
}

// Function to check if a cell is percolating
int is_percolating(int i, int j) {
  // Check if the cell is open
  if (!is_open(i, j)) {
    return 0;
  }

  // Check if the cell is on the top edge
  if (is_top_edge(i)) {
    return 1;
  }

  // Check if the cell is on the bottom edge
  if (is_bottom_edge(i)) {
    return 1;
  }

  // Check if the cell is on the left edge
  if (is_left_edge(j)) {
    // Check if the cell above is percolating
    if (is_percolating(i - 1, j)) {
      return 1;
    }
  }

  // Check if the cell is on the right edge
  if (is_right_edge(j)) {
    // Check if the cell above is percolating
    if (is_percolating(i - 1, j)) {
      return 1;
    }
  }

  // Check if the cell above is percolating
  if (is_percolating(i - 1, j)) {
    return 1;
  }

  // Check if the cell below is percolating
  if (is_percolating(i + 1, j)) {
    return 1;
  }

  // Check if the cell to the left is percolating
  if (is_percolating(i, j - 1)) {
    return 1;
  }

  // Check if the cell to the right is percolating
  if (is_percolating(i, j + 1)) {
    return 1;
  }

  // The cell is not percolating
  return 0;
}

// Function to check if the grid is percolating
int is_grid_percolating() {
  // Check if any of the cells on the bottom edge are percolating
  for (int j = 0; j < GRID_SIZE; j++) {
    if (is_percolating(GRID_SIZE - 1, j)) {
      return 1;
    }
  }

  // The grid is not percolating
  return 0;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random grid
  generate_grid();

  // Print the grid
  print_grid();

  // Check if the grid is percolating
  if (is_grid_percolating()) {
    printf("The grid is percolating.\n");
  } else {
    printf("The grid is not percolating.\n");
  }

  return 0;
}