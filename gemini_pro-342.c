//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  int grid[HEIGHT][WIDTH];
  int nextGrid[HEIGHT][WIDTH];
  int i, j;

  // Initialize the grid with random values
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Main game loop
  while (1) {
    // Calculate the next state of the grid
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        int neighbors = 0;

        // Count the number of neighbors that are alive
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (k == 0 && l == 0) {
              continue;
            }
            int x = (i + k + HEIGHT) % HEIGHT;
            int y = (j + l + WIDTH) % WIDTH;
            neighbors += grid[x][y];
          }
        }

        // Apply the rules of the Game of Life
        if (grid[i][j] == 1) {
          if (neighbors < 2 || neighbors > 3) {
            nextGrid[i][j] = 0;
          } else {
            nextGrid[i][j] = 1;
          }
        } else {
          if (neighbors == 3) {
            nextGrid[i][j] = 1;
          } else {
            nextGrid[i][j] = 0;
          }
        }
      }
    }

    // Swap the current grid with the next grid
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        grid[i][j] = nextGrid[i][j];
      }
    }

    // Print the grid to the screen
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 1) {
          printf("*");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    // Sleep for a short period of time
    usleep(100000);
  }

  return 0;
}