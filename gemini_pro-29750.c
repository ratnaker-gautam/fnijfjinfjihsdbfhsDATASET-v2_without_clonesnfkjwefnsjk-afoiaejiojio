//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the grid
int grid[GRID_WIDTH][GRID_HEIGHT];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid[i][j] = (rand() % 100) < OPEN_PROBABILITY * 100;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      printf("%c", grid[i][j] ? 'O' : 'X');
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int x, int y) {
  return grid[x][y];
}

// Check if a cell is on the grid
int is_on_grid(int x, int y) {
  return x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT;
}

// Check if a cell is part of a percolating cluster
int is_percolating(int x, int y) {
  // Check if the cell is open
  if (!is_open(x, y)) {
    return 0;
  }

  // Check if the cell is on the top or bottom row
  if (y == 0 || y == GRID_HEIGHT - 1) {
    return 1;
  }

  // Check if the cell is connected to a percolating cluster above or below
  return is_percolating(x, y - 1) || is_percolating(x, y + 1);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the grid
  printf("Initial grid:\n");
  print_grid();

  // Check if the grid percolates
  int percolates = 0;
  for (int i = 0; i < GRID_WIDTH; i++) {
    if (is_percolating(i, 0)) {
      percolates = 1;
      break;
    }
  }

  // Print the result
  printf("\nDoes the grid percolate? %s\n", percolates ? "Yes" : "No");

  return 0;
}