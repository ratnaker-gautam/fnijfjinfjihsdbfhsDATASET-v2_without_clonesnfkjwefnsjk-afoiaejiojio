//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: retro
// Percolation Simulator Retro Style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GRID_SIZE 20
#define MAX_ATTEMPTS 2000

// Types
typedef struct {
  int x;
  int y;
} Point;

// Grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == 0) {
        printf(".");
      } else {
        printf("X");
      }
    }
    printf("\n");
  }
}

// Function to check if a point is valid
int is_valid(Point point) {
  return point.x >= 0 && point.x < GRID_SIZE && point.y >= 0 && point.y < GRID_SIZE;
}

// Function to check if a point is open
int is_open(Point point) {
  return grid[point.x][point.y] == 1;
}

// Function to open a point
void open_point(Point point) {
  if (!is_valid(point) || is_open(point)) {
    return;
  }
  grid[point.x][point.y] = 1;
}

// Function to check if the grid percolates
int percolates() {
  // Check if the first row is open
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open((Point){i, 0})) {
      return 1;
    }
  }

  // Check if the last row is open
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open((Point){i, GRID_SIZE - 1})) {
      return 1;
    }
  }

  return 0;
}

// Main function
int main() {
  // Set the random seed
  srand((unsigned int)time(NULL));

  // Initialize the grid
  init_grid();

  // Open random cells
  int attempts = 0;
  while (!percolates() && attempts < MAX_ATTEMPTS) {
    // Open a random point
    Point point = (Point){rand() % GRID_SIZE, rand() % GRID_SIZE};
    open_point(point);
    attempts++;
  }

  // Print the grid
  printf("Grid:\n");
  print_grid();

  // Check if the grid percolates
  if (percolates()) {
    printf("Percolated!\n");
  } else {
    printf("Did not percolate.\n");
  }

  return 0;
}