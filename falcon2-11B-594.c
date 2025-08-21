//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
// Paranoia mode: On

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Set the seed for random number generation
  srand(time(NULL));

  // Define the size of the grid
  int gridSize = 1000;

  // Initialize the grid with all cells as empty
  int grid[gridSize][gridSize];
  for (int i = 0; i < gridSize; i++) {
    for (int j = 0; j < gridSize; j++) {
      grid[i][j] = 0;
    }
  }

  // Set up the boundaries of the grid
  int boundary[4][2] = {{0, 0}, {0, gridSize - 1}, {gridSize - 1, gridSize - 1}, {gridSize - 1, 0}};

  // Function to check if a cell is connected to the boundary
  int isConnected(int x, int y) {
    for (int i = 0; i < 4; i++) {
      int dx = boundary[i][0] - x;
      int dy = boundary[i][1] - y;
      if (dx == 0 && dy == 0) {
        continue;
      }
      if (dx!= 0 || dy!= 0) {
        return 1;
      }
    }
    return 0;
  }

  // Function to percolate the grid
  void percolate() {
    for (int i = 0; i < gridSize; i++) {
      for (int j = 0; j < gridSize; j++) {
        if (grid[i][j] == 0 && isConnected(i, j)) {
          grid[i][j] = 1;
        }
      }
    }
  }

  // Main loop for percolation
  int count = 0;
  while (count < 1000) {
    percolate();
    count++;
  }

  // Print the final state of the grid
  for (int i = 0; i < gridSize; i++) {
    for (int j = 0; j < gridSize; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}