//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {

  // Create a 2D array of integers to store the state of the percolating grid
  int **grid = NULL;
  grid = malloc(MAX_SIZE * sizeof(int *));
  for (int i = 0; i < MAX_SIZE; i++) {
    grid[i] = malloc(MAX_SIZE * sizeof(int));
  }

  // Initialize the grid with random values
  srand(time(NULL));
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Percolate the water
  percolation(grid);

  // Print the final state of the grid
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Free the memory allocated for the grid
  for (int i = 0; i < MAX_SIZE; i++) {
    free(grid[i]);
  }
  free(grid);

  return 0;
}

void percolation(int **grid) {
  // Define the four directions of water flow
  int dx[] = {1, -1, 0, 0};
  int dy[] = {0, 0, 1, -1};

  // Iterate over the grid
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      // If the cell is not saturated and has water above it
      if (grid[i][j] == 1 && grid[i][j] != 2) {
        // Iterate over the four directions
        for (int k = 0; k < 4; k++) {
          // Check if the neighboring cell has not been saturated and has water
          int x = i + dx[k];
          int y = j + dy[k];
          if (x >= 0 && x < MAX_SIZE && y >= 0 && y < MAX_SIZE && grid[x][y] == 0) {
            // Saturate the neighboring cell
            grid[x][y] = 2;
          }
        }
      }
    }
  }
}