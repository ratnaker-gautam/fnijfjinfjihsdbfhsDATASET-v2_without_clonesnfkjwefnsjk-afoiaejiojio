//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the number of simulations
#define NUM_SIMULATIONS 1000

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Initialize each cell to be closed
      grid[i][j] = 0;
    }
  }
}

// Function to open a cell
void open_cell(int row, int col) {
  // Check if the cell is already open
  if (grid[row][col] == 1) {
    return;
  }

  // Open the cell
  grid[row][col] = 1;
}

// Function to check if a cell is open
int is_cell_open(int row, int col) {
  return grid[row][col] == 1;
}

// Function to check if a cell is on the top row
int is_cell_on_top_row(int row) {
  return row == 0;
}

// Function to check if a cell is on the bottom row
int is_cell_on_bottom_row(int row) {
  return row == GRID_SIZE - 1;
}

// Function to check if a cell is on the leftmost column
int is_cell_on_leftmost_column(int col) {
  return col == 0;
}

// Function to check if a cell is on the rightmost column
int is_cell_on_rightmost_column(int col) {
  return col == GRID_SIZE - 1;
}

// Function to check if a cell is percolating
int is_cell_percolating(int row, int col) {
  // Check if the cell is open
  if (!is_cell_open(row, col)) {
    return 0;
  }

  // Check if the cell is on the top row
  if (is_cell_on_top_row(row)) {
    return 1;
  }

  // Check if the cell is on the bottom row
  if (is_cell_on_bottom_row(row)) {
    return 1;
  }

  // Check if the cell is on the leftmost column
  if (is_cell_on_leftmost_column(col)) {
    // Check if the cell above is percolating
    if (is_cell_percolating(row - 1, col)) {
      return 1;
    }
  }

  // Check if the cell is on the rightmost column
  if (is_cell_on_rightmost_column(col)) {
    // Check if the cell above is percolating
    if (is_cell_percolating(row - 1, col)) {
      return 1;
    }
  }

  // Check if the cell above is percolating
  if (is_cell_percolating(row - 1, col)) {
    return 1;
  }

  // Check if the cell to the left is percolating
  if (is_cell_percolating(row, col - 1)) {
    return 1;
  }

  // Check if the cell to the right is percolating
  if (is_cell_percolating(row, col + 1)) {
    return 1;
  }

  // The cell is not percolating
  return 0;
}

// Function to simulate percolation
void simulate_percolation() {
  // Initialize the grid
  initialize_grid();

  // Open random cells
  for (int i = 0; i < GRID_SIZE * GRID_SIZE / 2; i++) {
    int row = rand() % GRID_SIZE;
    int col = rand() % GRID_SIZE;
    open_cell(row, col);
  }

  // Check if the grid is percolating
  int is_percolating = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_cell_percolating(GRID_SIZE - 1, i)) {
      is_percolating = 1;
      break;
    }
  }

  // Print the result
  if (is_percolating) {
    printf("The grid is percolating!\n");
  } else {
    printf("The grid is not percolating.\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate percolation multiple times
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    simulate_percolation();
  }

  return 0;
}