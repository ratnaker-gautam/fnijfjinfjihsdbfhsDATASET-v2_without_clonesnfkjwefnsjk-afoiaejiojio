//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

#define ALIVE 'X'
#define DEAD ' '

int main() {
  char grid[HEIGHT][WIDTH];

  // Initialize the grid to all dead cells
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = DEAD;
    }
  }

  // Set some initial live cells
  grid[10][10] = ALIVE;
  grid[10][11] = ALIVE;
  grid[10][12] = ALIVE;

  // Run the simulation for 100 generations
  for (int generation = 0; generation < 100; generation++) {
    // Print the current generation
    printf("Generation %d\n", generation);
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }

    // Calculate the next generation
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        int numNeighbors = 0;

        // Count the number of live neighbors
        for (int di = -1; di <= 1; di++) {
          for (int dj = -1; dj <= 1; dj++) {
            if (i + di >= 0 && i + di < HEIGHT && j + dj >= 0 && j + dj < WIDTH && grid[i + di][j + dj] == ALIVE) {
              numNeighbors++;
            }
          }
        }

        // Apply the rules of the Game of Life
        if (grid[i][j] == ALIVE) {
          if (numNeighbors < 2 || numNeighbors > 3) {
            grid[i][j] = DEAD;
          }
        } else {
          if (numNeighbors == 3) {
            grid[i][j] = ALIVE;
          }
        }
      }
    }
  }

  return 0;
}