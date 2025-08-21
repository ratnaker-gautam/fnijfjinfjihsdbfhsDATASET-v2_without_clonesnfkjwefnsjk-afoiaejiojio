//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_SIM_SIZE 1024
#define MAX_WATER_LEVEL 10

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a grid of squares
  int **grid = (int **)malloc(MAX_SIM_SIZE * sizeof(int *));
  for (int i = 0; i < MAX_SIM_SIZE; i++) {
    grid[i] = (int *)malloc(MAX_SIM_SIZE * sizeof(int));
  }

  // Initialize the water level
  for (int i = 0; i < MAX_SIM_SIZE; i++) {
    for (int j = 0; j < MAX_SIM_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Simulate the percolation
  int num_steps = 0;
  while (!all_dry(grid)) {
    // Randomly choose a square
    int x = rand() % MAX_SIM_SIZE;
    int y = rand() % MAX_SIM_SIZE;

    // If the square is not already wet and the water level is not at maximum
    if (grid[x][y] == 0 && grid[x][y] < MAX_WATER_LEVEL) {
      // Set the square wet
      grid[x][y] = 1;

      // Spread the water to neighboring squares
      spread_water(grid, x, y);

      // Increment the number of steps
      num_steps++;
    }
  }

  // Print the number of steps
  printf("Number of steps: %d\n", num_steps);

  // Free the memory
  for (int i = 0; i < MAX_SIM_SIZE; i++) {
    free(grid[i]);
  }
  free(grid);

  return 0;
}

void spread_water(int **grid, int x, int y) {
  // Spread water to the north
  if (grid[x][y - 1] == 0) {
    grid[x][y - 1] = 1;
  }

  // Spread water to the south
  if (grid[x][y + 1] == 0) {
    grid[x][y + 1] = 1;
  }

  // Spread water to the east
  if (grid[x + 1][y] == 0) {
    grid[x + 1][y] = 1;
  }

  // Spread water to the west
  if (grid[x - 1][y] == 0) {
    grid[x - 1][y] = 1;
  }
}

int all_dry(int **grid) {
  for (int i = 0; i < MAX_SIM_SIZE; i++) {
    for (int j = 0; j < MAX_SIM_SIZE; j++) {
      if (grid[i][j] != 0) {
        return 0;
      }
    }
  }

  return 1;
}