//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 100

// Define the game of life rules
#define ALIVE 1
#define DEAD 0

// Define the grid as a 2D array
int grid[GRID_SIZE][GRID_SIZE];

// Define the number of alive cells
int aliveCount = 0;

// Define the number of dead cells
int deadCount = 0;

// Define the game of life rules
void updateGrid() {
  // Loop through the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // If the cell is alive and has two or three alive neighbors, keep it alive
      if (grid[i][j] == ALIVE && getNeighborCount(i, j) >= 2 && getNeighborCount(i, j) <= 3) {
        grid[i][j] = ALIVE;
      }
      // If the cell is dead and has exactly three alive neighbors, bring it to life
      else if (grid[i][j] == DEAD && getNeighborCount(i, j) == 3) {
        grid[i][j] = ALIVE;
      }
      // Otherwise, the cell dies
      else {
        grid[i][j] = DEAD;
      }
    }
  }
}

// Get the number of alive neighbors of a cell
int getNeighborCount(int i, int j) {
  int count = 0;
  for (int k = -1; k <= 1; k++) {
    for (int l = -1; l <= 1; l++) {
      if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
        if (grid[i + k][j + l] == ALIVE) {
          count++;
        }
      }
    }
  }
  return count;
}

int main() {
  // Initialize the grid with random values
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() % 2) == 0 ? ALIVE : DEAD;
    }
  }

  // Run the game of life for 100 generations
  for (int gen = 0; gen < 100; gen++) {
    updateGrid();
    printf("Generation %d: %d alive cells\n", gen, aliveCount);
  }

  return 0;
}