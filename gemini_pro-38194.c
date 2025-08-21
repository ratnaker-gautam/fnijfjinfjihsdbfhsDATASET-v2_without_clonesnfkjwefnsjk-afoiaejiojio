//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 20
#define HEIGHT 20

// Probability of a cell being open
#define P 0.5

// Cell states
#define CLOSED 0
#define OPEN 1

// Grid of cells
int grid[WIDTH][HEIGHT];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? OPEN : CLOSED;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", grid[i][j] ? 'O' : 'X');
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int x, int y) {
  return grid[x][y] == OPEN;
}

// Check if a cell is in bounds
int is_in_bounds(int x, int y) {
  return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

// Recursively check if a cell is connected to the top of the grid
int is_connected_to_top(int x, int y) {
  if (!is_in_bounds(x, y) || !is_open(x, y)) {
    return 0;
  }

  if (y == 0) {
    return 1;
  }

  return is_connected_to_top(x - 1, y) || is_connected_to_top(x + 1, y) || is_connected_to_top(x, y - 1);
}

// Check if the grid percolates
int does_percolate() {
  for (int i = 0; i < WIDTH; i++) {
    if (is_connected_to_top(i, HEIGHT - 1)) {
      return 1;
    }
  }

  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  // Check if the grid percolates
  int percolates = does_percolate();

  // Print the final grid
  printf("\nFinal grid:\n");
  print_grid();

  // Print the percolation status
  printf("\nPercolation status: %s\n", percolates ? "Percolates" : "Does not percolate");

  return 0;
}