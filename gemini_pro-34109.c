//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of simulation steps
#define SIMULATION_STEPS 1000

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the open probability, then the cell is open
      if (r < OPEN_PROBABILITY) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int x, int y) {
  return grid[x][y] == 1;
}

// Check if a cell is closed
int is_closed(int x, int y) {
  return grid[x][y] == 0;
}

// Check if a cell is on the top edge of the grid
int is_on_top_edge(int x) {
  return x == 0;
}

// Check if a cell is on the bottom edge of the grid
int is_on_bottom_edge(int x) {
  return x == GRID_SIZE - 1;
}

// Check if a cell is on the left edge of the grid
int is_on_left_edge(int y) {
  return y == 0;
}

// Check if a cell is on the right edge of the grid
int is_on_right_edge(int y) {
  return y == GRID_SIZE - 1;
}

// Check if a cell is adjacent to an open cell
int has_adjacent_open_cell(int x, int y) {
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      // Make sure we don't check the cell itself
      if (i == 0 && j == 0) {
        continue;
      }

      // Check if the adjacent cell is open
      if (is_open(x + i, y + j)) {
        return 1;
      }
    }
  }

  return 0;
}

// Perform a percolation simulation
void perform_simulation() {
  // Initialize the grid
  initialize_grid();

  // Print the initial grid
  printf("\nInitial grid:\n");
  print_grid();

  // Perform the simulation steps
  for (int i = 0; i < SIMULATION_STEPS; i++) {
    // Choose a random cell
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;

    // Check if the cell is open and has an adjacent open cell
    if (is_open(x, y) && has_adjacent_open_cell(x, y)) {
      // Open the cell
      grid[x][y] = 1;
    }
  }

  // Print the final grid
  printf("\nFinal grid:\n");
  print_grid();

  // Check if the grid percolates
  int percolates = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_open(i, 0) && is_open(i, GRID_SIZE - 1)) {
      percolates = 1;
      break;
    }
  }

  // Print the result
  if (percolates) {
    printf("\nThe grid percolates.\n");
  } else {
    printf("\nThe grid does not percolate.\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Perform the simulation
  perform_simulation();

  return 0;
}