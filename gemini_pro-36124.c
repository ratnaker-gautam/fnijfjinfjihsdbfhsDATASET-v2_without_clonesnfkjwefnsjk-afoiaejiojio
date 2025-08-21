//GEMINI-pro DATASET v1.0 Category: Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int grid[WIDTH][HEIGHT];

int main() {
  srand(time(NULL));

  // Initialize the grid
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = 0;
    }
  }

  // Create a glider
  grid[20][10] = 1;
  grid[21][10] = 1;
  grid[22][10] = 1;
  grid[20][11] = 1;
  grid[21][12] = 1;

  // Game loop
  while (1) {
    // Display the grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (grid[j][i] == 1) {
          printf("⬛");
        } else {
          printf("⬜");
        }
      }
      printf("\n");
    }

    // Update the grid
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        int count = 0;

        // Count the number of alive neighbors
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT && grid[i + k][j + l] == 1) {
              count++;
            }
          }
        }

        // Apply the rules of the game of life
        if (grid[i][j] == 1) {
          if (count < 2 || count > 3) {
            grid[i][j] = 0;
          }
        } else {
          if (count == 3) {
            grid[i][j] = 1;
          }
        }
      }
    }

    // Wait for a key press
    getchar();
  }

  return 0;
}