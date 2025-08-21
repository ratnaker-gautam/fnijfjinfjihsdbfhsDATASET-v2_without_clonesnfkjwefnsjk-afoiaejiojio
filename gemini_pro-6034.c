//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 50
#define MAX_GENERATIONS 100

// The grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// The number of alive cells in the grid
int num_alive;

// The number of generations that have passed
int generation;

// Initialize the grid with random values
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
      if (grid[i][j]) {
        num_alive++;
      }
    }
  }
}

// Print the grid to the screen
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d", grid[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int nx = x + i;
      int ny = y + j;
      if (nx < 0 || nx >= GRID_SIZE || ny < 0 || ny >= GRID_SIZE) {
        continue;
      }
      if (grid[nx][ny]) {
        count++;
      }
    }
  }
  return count;
}

// Update the grid to the next generation
void update_grid() {
  // Create a temporary grid to store the next generation
  int next_grid[GRID_SIZE][GRID_SIZE];

  // Iterate over each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Count the number of alive neighbors of the cell
      int neighbors = count_neighbors(i, j);

      // Update the cell's state based on the number of alive neighbors
      if (grid[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          next_grid[i][j] = 1;
        } else {
          next_grid[i][j] = 0;
          num_alive--;
        }
      } else {
        if (neighbors == 3) {
          next_grid[i][j] = 1;
          num_alive++;
        } else {
          next_grid[i][j] = 0;
        }
      }
    }
  }

  // Copy the temporary grid to the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = next_grid[i][j];
    }
  }

  // Increment the generation counter
  generation++;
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
  for (int i = 0; i < MAX_GENERATIONS; i++) {
    update_grid();

    // Print the grid after each generation
    printf("Generation %d:\n", generation);
    print_grid();

    // Check if all cells are dead
    if (num_alive == 0) {
      printf("All cells are dead. Game over.\n");
      break;
    }
  }

  return 0;
}