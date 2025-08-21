//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 10

// Probability of a cell being open
#define P 0.5

// Number of iterations
#define ITERATIONS 1000

// Initialize the grid
void init_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < P * RAND_MAX);
    }
  }
}

// Print the grid
void print_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Count the number of open cells in a row
int count_row(int grid[N][N], int row) {
  int count = 0;
  for (int i = 0; i < N; i++) {
    count += grid[row][i];
  }
  return count;
}

// Count the number of open cells in a column
int count_column(int grid[N][N], int column) {
  int count = 0;
  for (int i = 0; i < N; i++) {
    count += grid[i][column];
  }
  return count;
}

// Check if a cell is open
int is_open(int grid[N][N], int row, int column) {
  return grid[row][column];
}

// Check if a cell is connected to the top of the grid
int is_connected_top(int grid[N][N], int row, int column) {
  if (row == 0) {
    return 1;
  }
  return is_connected_top(grid, row - 1, column) && is_open(grid, row, column);
}

// Check if a cell is connected to the bottom of the grid
int is_connected_bottom(int grid[N][N], int row, int column) {
  if (row == N - 1) {
    return 1;
  }
  return is_connected_bottom(grid, row + 1, column) && is_open(grid, row, column);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the grid
  int grid[N][N];
  init_grid(grid);

  // Print the grid
  print_grid(grid);

  // Count the number of open cells
  int open_cells = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      open_cells += grid[i][j];
    }
  }

  // Print the number of open cells
  printf("Number of open cells: %d\n", open_cells);

  // Count the number of rows that are open
  int open_rows = 0;
  for (int i = 0; i < N; i++) {
    if (count_row(grid, i) == N) {
      open_rows++;
    }
  }

  // Print the number of open rows
  printf("Number of open rows: %d\n", open_rows);

  // Count the number of columns that are open
  int open_columns = 0;
  for (int i = 0; i < N; i++) {
    if (count_column(grid, i) == N) {
      open_columns++;
    }
  }

  // Print the number of open columns
  printf("Number of open columns: %d\n", open_columns);

  // Check if the grid is connected
  int is_connected = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (is_connected_top(grid, i, j) && is_connected_bottom(grid, i, j)) {
        is_connected = 1;
        break;
      }
    }
  }

  // Print if the grid is connected
  printf("Is the grid connected: %d\n", is_connected);

  return 0;
}