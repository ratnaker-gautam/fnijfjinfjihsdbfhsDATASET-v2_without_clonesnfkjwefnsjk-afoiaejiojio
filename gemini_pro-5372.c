//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 20
#define HEIGHT 20

// The grid
int grid[WIDTH][HEIGHT];

// Percolation threshold
#define THRESHOLD 0.5

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = 0;
    }
  }
}

// Function to open a cell
void open_cell(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }
  if (grid[x][y] == 1) {
    return;
  }
  grid[x][y] = 1;
}

// Function to check if a cell is open
int is_open(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return 0;
  }
  return grid[x][y] == 1;
}

// Function to check if the grid percolates
int does_percolate() {
  // Check the top row
  for (int i = 0; i < WIDTH; i++) {
    if (is_open(i, 0)) {
      // Flood fill from the top row
      if (flood_fill(i, 0)) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to perform a flood fill
int flood_fill(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return 0;
  }
  if (grid[x][y] == 0) {
    return 0;
  }
  grid[x][y] = 2;  // Mark the cell as visited
  // Recursively call flood_fill on the adjacent cells
  if (flood_fill(x + 1, y)) {
    return 1;
  }
  if (flood_fill(x - 1, y)) {
    return 1;
  }
  if (flood_fill(x, y + 1)) {
    return 1;
  }
  if (flood_fill(x, y - 1)) {
    return 1;
  }
  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Open a random number of cells
  int num_cells = WIDTH * HEIGHT;
  for (int i = 0; i < num_cells; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    open_cell(x, y);
  }

  // Check if the grid percolates
  int percolates = does_percolate();

  // Print the grid
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (grid[i][j] == 0) {
        printf(".");
      } else if (grid[i][j] == 1) {
        printf("#");
      } else if (grid[i][j] == 2) {
        printf("+");
      }
    }
    printf("\n");
  }

  // Print the result
  if (percolates) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}