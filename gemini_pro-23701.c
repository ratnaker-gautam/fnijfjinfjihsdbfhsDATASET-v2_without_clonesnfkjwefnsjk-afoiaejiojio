//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

// Grid size
#define GRID_SIZE 20

// Number of generations
#define GENERATIONS 100

// Initialize the grid
int grid[GRID_SIZE][GRID_SIZE];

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
      int neighbors = 0;

      // Count the number of neighbors
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }

          int x = i + k;
          int y = j + l;

          if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
            continue;
          }

          neighbors += grid[x][y];
        }
      }

      // Update the cell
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

int main() {
  // Initialize the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Print the grid
  print_grid();

  // Update the grid
  for (int i = 0; i < GENERATIONS; i++) {
    update_grid();
  }

  // Print the grid
  print_grid();

  return 0;
}