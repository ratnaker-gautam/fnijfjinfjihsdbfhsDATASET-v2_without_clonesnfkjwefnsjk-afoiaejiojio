//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

void main() {
  int w, h, n, i, j;
  scanf("Enter the dimensions of the grid (w,h): ", "%d %d", &w, &h);
  scanf("Enter the number of drops: ", "%d", &n);

  // Create a grid of squares
  int **grid = (int **)malloc(h * sizeof(int *));
  for (i = 0; i < h; i++) {
    grid[i] = (int *)malloc(w * sizeof(int));
  }

  // Initialize the grid
  for (i = 0; i < h; i++) {
    for (j = 0; j < w; j++) {
      grid[i][j] = 0;
    }
  }

  // Simulate the drops
  for (i = 0; i < n; i++) {
    scanf("Enter the location of the drop (x,y): ", "%d %d", &i, &j);
    grid[i][j] = 1;
  }

  // Percolation algorithm
  for (i = 0; i < h; i++) {
    for (j = 0; j < w; j++) {
      if (grid[i][j] == 1) {
        // Check if the cell is the top cell
        if (i == 0) {
          grid[i][j] = 2;
        } else {
          // Check if the cell is connected to the top cell
          if (grid[i - 1][j] == 2) {
            grid[i][j] = 2;
          }
        }
      }
    }
  }

  // Print the results
  for (i = 0; i < h; i++) {
    for (j = 0; j < w; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Free the memory
  for (i = 0; i < h; i++) {
    free(grid[i]);
  }
  free(grid);

  return 0;
}