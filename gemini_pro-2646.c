//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 50

// Define the number of generations to simulate
#define NUM_GENERATIONS 100

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid with random values
void initialize_grid() {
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

// Count the number of living neighbors of a cell
int count_neighbors(int i, int j) {
  int count = 0;
  for (int a = -1; a <= 1; a++) {
    for (int b = -1; b <= 1; b++) {
      if (a == 0 && b == 0) {
        continue;
      }
      int x = i + a;
      int y = j + b;
      if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        continue;
      }
      count += grid[x][y];
    }
  }
  return count;
}

// Update the grid based on the rules of the Game of Life
void update_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int neighbors = count_neighbors(i, j);
      if (grid[i][j] == 1) {
        if (neighbors < 2 || neighbors > 3) {
          grid[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          grid[i][j] = 1;
        }
      }
    }
  }
}

// Run the Game of Life simulation
void run_simulation() {
  for (int i = 0; i < NUM_GENERATIONS; i++) {
    update_grid();
    printf("Generation %d:\n", i + 1);
    print_grid();
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  initialize_grid();

  // Run the simulation
  run_simulation();

  return 0;
}