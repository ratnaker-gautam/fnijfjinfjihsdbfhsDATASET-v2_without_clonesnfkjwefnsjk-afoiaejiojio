//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Side length of the grid

// Grid of cells, each of which can be either open or closed
int grid[N][N];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0; // Initially, all cells are closed
    }
  }
}

// Function to open a cell at a given coordinates
void open_cell(int x, int y) {
  if (x >= 0 && x < N && y >= 0 && y < N) {
    grid[x][y] = 1; // Open the cell
  }
}

// Function to check if a cell is open
int is_open(int x, int y) {
  if (x >= 0 && x < N && y >= 0 && y < N) {
    return grid[x][y]; // Return 1 if open, 0 otherwise
  } else {
    return 0; // Return 0 if the cell is outside the grid
  }
}

// Function to perform a depth-first search from a given cell
void dfs(int x, int y) {
  // Mark the cell as visited
  grid[x][y] = 2; // 2 represents a visited cell

  // Recursively visit all neighboring cells
  if (is_open(x + 1, y)) {
    dfs(x + 1, y);
  }
  if (is_open(x - 1, y)) {
    dfs(x - 1, y);
  }
  if (is_open(x, y + 1)) {
    dfs(x, y + 1);
  }
  if (is_open(x, y - 1)) {
    dfs(x, y - 1);
  }
}

// Function to check if the grid percolates
int percolates() {
  // Initialize the grid
  init_grid();

  // Open cells randomly
  for (int i = 0; i < N * N / 2; i++) {
    int x = rand() % N;
    int y = rand() % N;
    open_cell(x, y);
  }

  // Perform a depth-first search from the top row
  for (int i = 0; i < N; i++) {
    if (is_open(i, 0)) {
      dfs(i, 0);
    }
  }

  // Check if any cell in the bottom row was visited
  for (int i = 0; i < N; i++) {
    if (grid[i][N - 1] == 2) {
      return 1; // Percolates
    }
  }

  return 0; // Does not percolate
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Run the percolation simulation multiple times
  int num_trials = 1000;
  int num_percolates = 0;
  for (int i = 0; i < num_trials; i++) {
    if (percolates()) {
      num_percolates++;
    }
  }

  // Print the results
  double percolation_probability = (double)num_percolates / num_trials;
  printf("Percolation probability: %.2f%%\n", percolation_probability * 100);

  return 0;
}