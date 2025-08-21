//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  20
#define HEIGHT 20

// 0: closed, 1: open
int grid[WIDTH][HEIGHT];

// Initialize the grid with all cells closed.
void init_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a cell at the given coordinates.
void open_cell(int x, int y) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
    grid[x][y] = 1;
  }
}

// Check if a cell is open.
int is_open(int x, int y) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
    return grid[x][y];
  } else {
    return 0;
  }
}

// Print the grid.
void print_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if the grid percolates.
int percolates() {
  // Check if any cell in the top row is open.
  for (int i = 0; i < WIDTH; i++) {
    if (is_open(i, 0)) {
      // Recursively check if there is a path from the open cell to the bottom row.
      if (dfs(i, 0)) {
        return 1;
      }
    }
  }

  // If no path was found, the grid does not percolate.
  return 0;
}

// Perform a depth-first search to check if there is a path from the given cell to the bottom row.
int dfs(int x, int y) {
  // If we have reached the bottom row, we have found a path.
  if (y == HEIGHT - 1) {
    return 1;
  }

  // Try to move in all four directions.
  if (is_open(x - 1, y) && dfs(x - 1, y)) {
    return 1;
  }
  if (is_open(x + 1, y) && dfs(x + 1, y)) {
    return 1;
  }
  if (is_open(x, y - 1) && dfs(x, y - 1)) {
    return 1;
  }
  if (is_open(x, y + 1) && dfs(x, y + 1)) {
    return 1;
  }

  // If no path was found, return 0.
  return 0;
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the grid.
  init_grid();

  // Open a random number of cells.
  for (int i = 0; i < WIDTH * HEIGHT / 2; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    open_cell(x, y);
  }

  // Print the grid.
  print_grid();

  // Check if the grid percolates.
  if (percolates()) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}