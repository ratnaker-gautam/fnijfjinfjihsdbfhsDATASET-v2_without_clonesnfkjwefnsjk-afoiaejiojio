//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Set up the grid
  int grid[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}
  };

  // Initialize the grid to all blocked
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      grid[i][j] = 0;
    }
  }

  // Start the percolation simulation
  int steps = 0;
  while (steps < 100) {
    // Randomly select a cell
    int x = rand() % 8;
    int y = rand() % 8;

    // Check if the cell is already open
    if (grid[x][y] == 0) {
      continue;
    }

    // Check the neighboring cells
    int n = 0;
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        int newX = x + i;
        int newY = y + j;

        // Check if the neighboring cell is open
        if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8 && grid[newX][newY] == 1) {
          n++;
        }
      }
    }

    // Open the cell if it is connected to at least 2 other open cells
    if (n >= 2) {
      grid[x][y] = 1;
      steps++;
    } else {
      grid[x][y] = 0;
    }
  }

  // Print the final grid
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}