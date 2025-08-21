//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 20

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

// Count the number of living neighbors for a given cell
int count_neighbors(int i, int j) {
  int count = 0;

  // Check the 8 neighboring cells
  for (int k = -1; k <= 1; k++) {
    for (int l = -1; l <= 1; l++) {
      // Skip the cell itself
      if (k == 0 && l == 0) {
        continue;
      }

      // Check if the neighbor is within the grid
      if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
        // Increment the count if the neighbor is alive
        if (grid[i + k][j + l] == 1) {
          count++;
        }
      }
    }
  }

  return count;
}

// Update the grid based on the rules of the Game of Life
void update_grid() {
  // Create a temporary grid to store the updated values
  int temp_grid[GRID_SIZE][GRID_SIZE];

  // Loop through each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Count the number of living neighbors
      int neighbors = count_neighbors(i, j);

      // Update the cell based on the rules of the Game of Life
      if (grid[i][j] == 1) {
        // If the cell is alive, it will die if it has less than 2 or more than 3 living neighbors
        if (neighbors < 2 || neighbors > 3) {
          temp_grid[i][j] = 0;
        } else {
          // Otherwise, the cell remains alive
          temp_grid[i][j] = 1;
        }
      } else {
        // If the cell is dead, it will come to life if it has exactly 3 living neighbors
        if (neighbors == 3) {
          temp_grid[i][j] = 1;
        } else {
          // Otherwise, the cell remains dead
          temp_grid[i][j] = 0;
        }
      }
    }
  }

  // Copy the temporary grid to the original grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = temp_grid[i][j];
    }
  }
}

// Run the Game of Life simulation
void run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  // Simulate the specified number of generations
  for (int i = 0; i < NUM_GENERATIONS; i++) {
    // Update the grid
    update_grid();

    // Print the updated grid
    printf("Generation %d:\n", i + 1);
    print_grid();
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Run the Game of Life simulation
  run_simulation();

  return 0;
}