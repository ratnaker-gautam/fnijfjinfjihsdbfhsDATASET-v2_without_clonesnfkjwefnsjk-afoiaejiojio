//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define TICKS 100

int main() {
  int grid[HEIGHT][WIDTH];
  int tick = 0;
  srand(time(NULL));

  // Initialize grid with random values
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Game of Life loop
  while (tick < TICKS) {
    // Count neighbors
    int neighbors[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        int count = 0;
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
              count += grid[i + k][j + l];
            }
          }
        }
        neighbors[i][j] = count;
      }
    }

    // Apply rules
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 0 && neighbors[i][j] == 3) {
          grid[i][j] = 1;
        } else if (grid[i][j] == 1 && (neighbors[i][j] < 2 || neighbors[i][j] > 3)) {
          grid[i][j] = 0;
        }
      }
    }

    // Print grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 0) {
          printf(".");
        } else {
          printf("*");
        }
      }
      printf("\n");
    }
    printf("\n");

    tick++;
  }

  return 0;
}