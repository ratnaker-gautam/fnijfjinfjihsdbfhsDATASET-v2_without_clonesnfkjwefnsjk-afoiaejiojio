//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define GRID_SIZE 50

// The grid of cells
char grid[GRID_SIZE][GRID_SIZE];

// The number of neighbors for each cell
int neighbors[GRID_SIZE][GRID_SIZE];

// Initialize the grid with random values
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Count the number of neighbors for each cell
void count_neighbors() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      neighbors[i][j] = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) {
            continue;
          }
          int x = (i + k + GRID_SIZE) % GRID_SIZE;
          int y = (j + l + GRID_SIZE) % GRID_SIZE;
          neighbors[i][j] += grid[x][y];
        }
      }
    }
  }
}

// Update the grid based on the number of neighbors
void update_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == 1) {
        if (neighbors[i][j] < 2 || neighbors[i][j] > 3) {
          grid[i][j] = 0;
        }
      } else {
        if (neighbors[i][j] == 3) {
          grid[i][j] = 1;
        }
      }
    }
  }
}

// Print the grid to the console
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", grid[i][j] ? '*' : ' ');
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Loop forever
  while (1) {
    // Count the number of neighbors for each cell
    count_neighbors();

    // Update the grid based on the number of neighbors
    update_grid();

    // Print the grid to the console
    print_grid();

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  return 0;
}