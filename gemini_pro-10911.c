//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the number of generations
#define NUM_GENERATIONS 100

// Define the cell states
#define ALIVE 1
#define DEAD 0

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid randomly
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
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

// Count the number of living neighbors
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int neighbor_x = x + i;
      int neighbor_y = y + j;
      if (neighbor_x < 0 || neighbor_x >= GRID_SIZE || neighbor_y < 0 || neighbor_y >= GRID_SIZE) {
        continue;
      }
      if (grid[neighbor_x][neighbor_y] == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

// Update the grid based on the rules of the game
void update_grid() {
  // Create a temporary grid to store the new state of the grid
  int new_grid[GRID_SIZE][GRID_SIZE];

  // Loop through each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Count the number of living neighbors
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the game
      if (grid[i][j] == ALIVE) {
        if (neighbors == 2 || neighbors == 3) {
          new_grid[i][j] = ALIVE;
        } else {
          new_grid[i][j] = DEAD;
        }
      } else if (grid[i][j] == DEAD) {
        if (neighbors == 3) {
          new_grid[i][j] = ALIVE;
        } else {
          new_grid[i][j] = DEAD;
        }
      }
    }
  }

  // Copy the new grid to the original grid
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
  printf("Initial grid:\n");
  print_grid();

  // Update the grid for the specified number of generations
  for (int i = 0; i < NUM_GENERATIONS; i++) {
    // Update the grid
    update_grid();

    // Print the updated grid
    printf("Generation %d:\n", i + 1);
    print_grid();
  }

  return 0;
}