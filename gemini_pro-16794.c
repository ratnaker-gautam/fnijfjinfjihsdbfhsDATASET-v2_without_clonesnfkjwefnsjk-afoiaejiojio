//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  int world[HEIGHT][WIDTH];
  int nextWorld[HEIGHT][WIDTH];

  // Initialize the world with random values
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      world[i][j] = rand() % 2;
    }
  }

  // Main game loop
  while (1) {
    // Display the world
    printf("\033[2J");
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf(world[i][j] ? "⬜️" : "⬛️");
      }
      printf("\n");
    }
    printf("\n");

    // Calculate the next generation
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        int neighbors = 0;

        // Count the number of living neighbors
        for (int dx = -1; dx <= 1; dx++) {
          for (int dy = -1; dy <= 1; dy++) {
            if (!(dx == 0 && dy == 0) &&
                i + dx >= 0 && i + dx < HEIGHT &&
                j + dy >= 0 && j + dy < WIDTH &&
                world[i + dx][j + dy]) {
              neighbors++;
            }
          }
        }

        // Apply the rules of the Game of Life
        if (world[i][j] && neighbors < 2) {
          nextWorld[i][j] = 0;
        } else if (world[i][j] && neighbors == 2 || neighbors == 3) {
          nextWorld[i][j] = 1;
        } else if (world[i][j] && neighbors > 3) {
          nextWorld[i][j] = 0;
        } else if (!world[i][j] && neighbors == 3) {
          nextWorld[i][j] = 1;
        }
      }
    }

    // Update the world
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        world[i][j] = nextWorld[i][j];
      }
    }

    // Sleep for a bit
    usleep(100000);
  }

  return 0;
}