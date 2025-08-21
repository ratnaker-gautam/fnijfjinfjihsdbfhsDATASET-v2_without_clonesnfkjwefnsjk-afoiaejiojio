//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 100

// Grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to generate a random grid
void generate_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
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
bool is_open(int x, int y) {
  return grid[x][y] == 1;
}

// Function to check if a cell is within the grid
bool is_in_bounds(int x, int y) {
  return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

// Function to check if a site is connected to the top of the grid
bool is_connected_to_top(int x, int y) {
  if (!is_open(x, y)) {
    return false;
  }
  if (y == 0) {
    return true;
  }
  return is_connected_to_top(x, y - 1);
}

// Function to check if a site is connected to the bottom of the grid
bool is_connected_to_bottom(int x, int y) {
  if (!is_open(x, y)) {
    return false;
  }
  if (y == GRID_SIZE - 1) {
    return true;
  }
  return is_connected_to_bottom(x, y + 1);
}

// Function to check if the grid percolates
bool percolates() {
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_connected_to_top(i, 0) && is_connected_to_bottom(i, GRID_SIZE - 1)) {
      return true;
    }
  }
  return false;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the grid
  generate_grid();

  // Print the grid
  print_grid();

  // Check if the grid percolates
  bool does_percolate = percolates();

  // Print the result
  printf("Does the grid percolate? %s\n", does_percolate ? "Yes" : "No");

  return 0;
}