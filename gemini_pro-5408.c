//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of iterations to run the simulation
#define NUM_ITERATIONS 1000

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Function to open a cell
void open_cell(int i, int j) {
  grid[i][j] = 1;
}

// Function to close a cell
void close_cell(int i, int j) {
  grid[i][j] = 0;
}

// Function to check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Function to check if a cell is closed
int is_closed(int i, int j) {
  return grid[i][j] == 0;
}

// Function to check if a cell is on the edge of the grid
int is_edge(int i, int j) {
  return i == 0 || j == 0 || i == GRID_SIZE - 1 || j == GRID_SIZE - 1;
}

// Function to check if a cell is in the center of the grid
int is_center(int i, int j) {
  return i > 0 && j > 0 && i < GRID_SIZE - 1 && j < GRID_SIZE - 1;
}

// Function to check if a cell is connected to the top of the grid
int is_connected_to_top(int i, int j) {
  return i == 0 || is_open(i - 1, j);
}

// Function to check if a cell is connected to the bottom of the grid
int is_connected_to_bottom(int i, int j) {
  return i == GRID_SIZE - 1 || is_open(i + 1, j);
}

// Function to check if a cell is connected to the left of the grid
int is_connected_to_left(int i, int j) {
  return j == 0 || is_open(i, j - 1);
}

// Function to check if a cell is connected to the right of the grid
int is_connected_to_right(int i, int j) {
  return j == GRID_SIZE - 1 || is_open(i, j + 1);
}

// Function to check if a cell is connected to any other cell
int is_connected(int i, int j) {
  return is_connected_to_top(i, j) || is_connected_to_bottom(i, j) || is_connected_to_left(i, j) || is_connected_to_right(i, j);
}

// Function to run the percolation simulation
int run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Open the cells with the given probability
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand() < OPEN_PROBABILITY) {
        open_cell(i, j);
      }
    }
  }

  // Count the number of open cells
  int num_open_cells = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (is_open(i, j)) {
        num_open_cells++;
      }
    }
  }

  // Check if the grid percolates
  int percolates = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_connected_to_top(i, 0) && is_connected_to_bottom(i, GRID_SIZE - 1)) {
      percolates = 1;
      break;
    }
  }

  // Return the number of open cells and whether the grid percolates
  return num_open_cells, percolates;
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (is_open(i, j)) {
        printf("O");
      } else {
        printf("X");
      }
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Run the simulation
  int num_open_cells, percolates;
  for (int i = 0; i < NUM_ITERATIONS; i++) {
    num_open_cells, percolates = run_simulation();

    // Print the results
    printf("Iteration %d:\n", i);
    printf("Number of open cells: %d\n", num_open_cells);
    printf("Grid percolates: %s\n", percolates ? "Yes" : "No");
    printf("\n");
  }

  return 0;
}