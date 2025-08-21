//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define EMPTY 0
#define OCCUPIED 1

// Initialize the grid with all cells empty
void init_grid(int grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = EMPTY;
    }
  }
}

// Print the grid for debugging
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is occupied
int is_occupied(int grid[GRID_SIZE][GRID_SIZE], int x, int y) {
  return grid[x][y] == OCCUPIED;
}

// Set a cell to occupied
void set_occupied(int grid[GRID_SIZE][GRID_SIZE], int x, int y) {
  grid[x][y] = OCCUPIED;
}

// Generate a random number between 0 and 1
int random_0_1() {
  return rand() % 2;
}

// The main percolation simulation function
int simulate_percolation(int grid[GRID_SIZE][GRID_SIZE], double p) {
  // Initialize the grid
  init_grid(grid);

  // Iterate over each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number to decide if the cell is occupied
      if (random_0_1() < p) {
        set_occupied(grid, i, j);
      }
    }
  }

  // Check if the grid percolates
  int percolates = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_occupied(grid, i, 0) && is_occupied(grid, i, GRID_SIZE - 1)) {
      percolates = 1;
      break;
    }
  }

  // Return whether the grid percolates
  return percolates;
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Initialize the grid
  int grid[GRID_SIZE][GRID_SIZE];

  // Set the probability of occupation
  double p = 0.5;

  // Run the simulation
  int percolates = simulate_percolation(grid, p);

  // Print the result
  if (percolates) {
    printf("The grid percolates!\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}