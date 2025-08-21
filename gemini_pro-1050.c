//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

// Grid of cells, each of which can be either open or closed.
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid with all cells closed.
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Function to open a cell at the given coordinates.
void open_cell(int x, int y) {
  if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
    return;
  }
  grid[x][y] = 1;
}

// Function to check if a cell at the given coordinates is open.
int is_cell_open(int x, int y) {
  if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
    return 0;
  }
  return grid[x][y];
}

// Function to perform a depth-first search of the grid starting from the given cell.
int dfs(int x, int y) {
  if (!is_cell_open(x, y)) {
    return 0;
  }

  // Mark the cell as visited.
  grid[x][y] = 2;

  // Recursively explore the neighboring cells.
  int count = 1;
  count += dfs(x + 1, y);
  count += dfs(x - 1, y);
  count += dfs(x, y + 1);
  count += dfs(x, y - 1);

  return count;
}

// Main function to run the percolation simulation.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the grid.
  init_grid();

  // Open a random number of cells.
  int num_open_cells = rand() % (GRID_SIZE * GRID_SIZE);
  for (int i = 0; i < num_open_cells; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    open_cell(x, y);
  }

  // Perform a depth-first search starting from the top row.
  int largest_cluster_size = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    int cluster_size = dfs(i, 0);
    if (cluster_size > largest_cluster_size) {
      largest_cluster_size = cluster_size;
    }
  }

  // Print the largest cluster size.
  printf("Largest cluster size: %d\n", largest_cluster_size);

  return 0;
}