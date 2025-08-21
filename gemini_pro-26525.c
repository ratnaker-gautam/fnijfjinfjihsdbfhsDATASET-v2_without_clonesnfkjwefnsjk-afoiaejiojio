//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the number of generations
#define GENERATIONS 100

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid with random values
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Print the grid to the console
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Update the grid according to the rules of the Game of Life
void update_grid() {
  int new_grid[GRID_SIZE][GRID_SIZE];

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int row = (i + k + GRID_SIZE) % GRID_SIZE;
          int col = (j + l + GRID_SIZE) % GRID_SIZE;
          neighbors += grid[row][col];
        }
      }

      // Apply the rules of the Game of Life
      if (grid[i][j] == 1) {
        if (neighbors < 2 || neighbors > 3) {
          new_grid[i][j] = 0;
        } else {
          new_grid[i][j] = 1;
        }
      } else {
        if (neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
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

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the initial grid
  print_grid();

  // Update the grid for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_grid();
  }

  // Print the final grid
  print_grid();

  return 0;
}