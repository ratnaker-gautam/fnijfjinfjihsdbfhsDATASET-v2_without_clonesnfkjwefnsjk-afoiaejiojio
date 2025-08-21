//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of iterations to run the simulation
#define ITERATIONS 1000

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a cell
void open_cell(int i, int j) {
  grid[i][j] = 1;
}

// Close a cell
void close_cell(int i, int j) {
  grid[i][j] = 0;
}

// Check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is closed
int is_closed(int i, int j) {
  return grid[i][j] == 0;
}

// Check if a cell is on the edge of the grid
int is_edge(int i, int j) {
  return i == 0 || i == GRID_SIZE - 1 || j == 0 || j == GRID_SIZE - 1;
}

// Check if a cell is percolating
int is_percolating(int i, int j) {
  // Check if the cell is open
  if (!is_open(i, j)) {
    return 0;
  }

  // Check if the cell is on the edge of the grid
  if (is_edge(i, j)) {
    return 1;
  }

  // Check if the cell is connected to a percolating cell
  return is_percolating(i - 1, j) || is_percolating(i + 1, j) ||
         is_percolating(i, j - 1) || is_percolating(i, j + 1);
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Open the cells
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand() < OPEN_PROBABILITY * RAND_MAX) {
        open_cell(i, j);
      }
    }
  }

  // Print the grid
  print_grid();

  // Check if the grid is percolating
  int percolating = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_percolating(i, 0)) {
      percolating = 1;
      break;
    }
  }

  // Print the result
  if (percolating) {
    printf("The grid is percolating.\n");
  } else {
    printf("The grid is not percolating.\n");
  }

  return 0;
}