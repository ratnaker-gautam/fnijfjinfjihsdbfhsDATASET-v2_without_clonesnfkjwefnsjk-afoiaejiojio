//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the grid
#define GRID_WIDTH 80
#define GRID_HEIGHT 25

// Define the number of generations to simulate
#define GENERATIONS 100

// Create a grid of cells
int grid[GRID_WIDTH][GRID_HEIGHT];

// Initialize the grid with random values
void init_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Print the grid to the console
void print_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int neighbor_x = x + i;
      int neighbor_y = y + j;
      if (neighbor_x < 0 || neighbor_x >= GRID_WIDTH) {
        continue;
      }
      if (neighbor_y < 0 || neighbor_y >= GRID_HEIGHT) {
        continue;
      }
      count += grid[neighbor_x][neighbor_y];
    }
  }
  return count;
}

// Update the grid based on the rules of the Game of Life
void update_grid() {
  int new_grid[GRID_WIDTH][GRID_HEIGHT];
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      int alive_neighbors = count_neighbors(i, j);
      if (grid[i][j] == 1) {
        new_grid[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? 1 : 0;
      } else {
        new_grid[i][j] = (alive_neighbors == 3) ? 1 : 0;
      }
    }
  }
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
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

  // Simulate the Game of Life for a number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    // Update the grid
    update_grid();

    // Print the updated grid
    print_grid();
  }

  return 0;
}