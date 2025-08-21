//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid of cells
int grid[100][100];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      grid[i][j] = 0;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to perform one iteration of the simulation
void simulate() {
  // Randomly select a cell
  int i = rand() % 100;
  int j = rand() % 100;

  // If the cell is open, it becomes closed
  if (grid[i][j] == 1) {
    grid[i][j] = 0;
  } else {
    // If the cell is closed, it becomes open
    grid[i][j] = 1;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  // Perform 100 iterations of the simulation
  for (int i = 0; i < 100; i++) {
    simulate();
  }

  // Print the final grid
  printf("\nFinal grid:\n");
  print_grid();

  return 0;
}