//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main(void) {
  int grid[HEIGHT][WIDTH];
  int newgrid[HEIGHT][WIDTH];

  // Initialize the grid randomly
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Main game loop
  while (1) {
    // Display the grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j] ? '0' : ' ');
      }
      printf("\n");
    }

    // Calculate the new grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        int count = 0;

        // Count the number of live neighbors
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (k == 0 && l == 0) {
              continue;
            }

            int x = (i + k + HEIGHT) % HEIGHT;
            int y = (j + l + WIDTH) % WIDTH;

            count += grid[x][y];
          }
        }

        // Apply the game of life rules
        if (grid[i][j] && count < 2) {
          newgrid[i][j] = 0;
        } else if (grid[i][j] && count <= 3) {
          newgrid[i][j] = 1;
        } else if (!grid[i][j] && count == 3) {
          newgrid[i][j] = 1;
        } else {
          newgrid[i][j] = 0;
        }
      }
    }

    // Copy the new grid to the old grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        grid[i][j] = newgrid[i][j];
      }
    }

    // Sleep for a bit
    sleep(1);
  }

  return 0;
}