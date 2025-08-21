//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdlib.h>
#include <stdio.h>

// Define the grid size
#define GRID_SIZE 20

// Define the number of iterations
#define NUM_ITERATIONS 10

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

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Update the grid
void update_grid() {
  int new_grid[GRID_SIZE][GRID_SIZE];

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int num_neighbors = 0;

      // Count the number of neighbors
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
            num_neighbors += grid[i + k][j + l];
          }
        }
      }

      // Apply the rules of the Game of Life
      if (grid[i][j] == 1) {
        new_grid[i][j] = (num_neighbors == 2 || num_neighbors == 3);
      } else {
        new_grid[i][j] = (num_neighbors == 3);
      }
    }
  }

  // Copy the new grid to the old grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}

int main() {
  // Initialize the grid
  init_grid();

  // Print the initial grid
  print_grid();

  // Update the grid for the specified number of iterations
  for (int i = 0; i < NUM_ITERATIONS; i++) {
    update_grid();

    // Print the updated grid
    print_grid();
  }

  return 0;
}