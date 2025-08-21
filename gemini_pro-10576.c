//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size.
#define GRID_SIZE 10

// Define the number of iterations.
#define ITERATIONS 1000

// Define the probability of a cell being open.
#define PROBABILITY 0.5

// Create the grid.
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid.
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a cell.
void open_cell(int i, int j) {
  grid[i][j] = 1;
}

// Close a cell.
void close_cell(int i, int j) {
  grid[i][j] = 0;
}

// Check if a cell is open.
int is_cell_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is closed.
int is_cell_closed(int i, int j) {
  return grid[i][j] == 0;
}

// Get the number of open cells in a row.
int get_num_open_cells_in_row(int row) {
  int num_open_cells = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_cell_open(row, i)) {
      num_open_cells++;
    }
  }
  return num_open_cells;
}

// Get the number of open cells in a column.
int get_num_open_cells_in_column(int column) {
  int num_open_cells = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_cell_open(i, column)) {
      num_open_cells++;
    }
  }
  return num_open_cells;
}

// Get the number of open cells in the grid.
int get_num_open_cells() {
  int num_open_cells = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (is_cell_open(i, j)) {
        num_open_cells++;
      }
    }
  }
  return num_open_cells;
}

// Print the grid.
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the grid.
  initialize_grid();

  // Open a random number of cells.
  for (int i = 0; i < GRID_SIZE * GRID_SIZE * PROBABILITY; i++) {
    int row = rand() % GRID_SIZE;
    int column = rand() % GRID_SIZE;
    open_cell(row, column);
  }

  // Print the grid.
  print_grid();

  // Iterate over the grid and count the number of open cells.
  int num_open_cells = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (is_cell_open(i, j)) {
        num_open_cells++;
      }
    }
  }

  // Print the number of open cells.
  printf("Number of open cells: %d\n", num_open_cells);

  return 0;
}