//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRID_SIZE 100

// Game of Life grid
int grid[GRID_SIZE][GRID_SIZE];

// Number of generations
int generations = 100;

// Initialize the grid randomly
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE && grid[i][j]) {
        count++;
      }
    }
  }

  // Subtract one to exclude the cell itself
  return count - grid[x][y];
}

// Update the grid according to the rules of the Game of Life
void update_grid() {
  int next_grid[GRID_SIZE][GRID_SIZE];

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the Game of Life
      if (grid[i][j]) {
        // A living cell with 2 or 3 living neighbors survives
        if (neighbors == 2 || neighbors == 3) {
          next_grid[i][j] = 1;
        } else {
          next_grid[i][j] = 0;  // Dies due to overpopulation or underpopulation
        }
      } else {
        // A dead cell with exactly 3 living neighbors becomes alive
        if (neighbors == 3) {
          next_grid[i][j] = 1;
        } else {
          next_grid[i][j] = 0;  // Remains dead
        }
      }
    }
  }

  // Copy the next grid to the current grid
  memcpy(grid, next_grid, sizeof(int) * GRID_SIZE * GRID_SIZE);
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

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Run the Game of Life for the specified number of generations
  for (int i = 0; i < generations; i++) {
    // Update the grid
    update_grid();

    // Print the grid
    print_grid();

    // Pause for a bit
    usleep(100000);
  }

  return 0;
}