//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

int grid[WIDTH][HEIGHT];

void init_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  init_grid();

  // Open a few random sites
  for (int i = 0; i < WIDTH * HEIGHT / 10; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    grid[x][y] = 1;
  }

  // Simulate percolation by repeatedly opening sites until a path from top to bottom is found
  while (1) {
    // Find a closed site
    int x, y;
    do {
      x = rand() % WIDTH;
      y = rand() % HEIGHT;
    } while (grid[x][y] == 1);

    // Open the site
    grid[x][y] = 1;

    // Check if there is a path from top to bottom
    int percolates = 0;
    for (int i = 0; i < WIDTH; i++) {
      if (grid[i][0] == 1) {
        // Follow the path down
        int j = 0;
        while (j < HEIGHT && grid[i][j] == 1) {
          j++;
        }
        if (j == HEIGHT) {
          percolates = 1;
          break;
        }
      }
    }

    if (percolates) {
      break;
    }
  }

  // Print the final grid
  print_grid();

  return 0;
}