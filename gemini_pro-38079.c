//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

// Create a grid of size GRID_SIZE x GRID_SIZE
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid with all cells closed
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a cell at a given position
void open_cell(int x, int y) {
  if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
    grid[x][y] = 1;
  }
}

// Check if a cell is open
int is_cell_open(int x, int y) {
  if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
    return grid[x][y];
  }
  return 0;
}

// Check if there is a path from the top to the bottom of the grid
int is_percolated() {
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[i][0] == 1) {
      for (int j = 0; j < GRID_SIZE; j++) {
        if (grid[j][GRID_SIZE - 1] == 1) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  initialize_grid();

  // Open some cells randomly
  for (int i = 0; i < GRID_SIZE * GRID_SIZE / 2; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    open_cell(x, y);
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