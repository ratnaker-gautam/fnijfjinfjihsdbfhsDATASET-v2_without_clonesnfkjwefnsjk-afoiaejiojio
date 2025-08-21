//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>

#define ALIVE '#'
#define DEAD '.'
#define GRIDSIZE 20 //Grid Size
#define NUMGENS 10 //Number of Generations

int main(int argc, char *argv[]) {
  char grid[GRIDSIZE][GRIDSIZE];
  int i, j, k, l, gen, alivecount;

  // Initial random grid
  for (i = 0; i < GRIDSIZE; i++) {
    for (j = 0; j < GRIDSIZE; j++) {
      grid[i][j] = rand() % 2 ? ALIVE : DEAD;
    }
  }

  // Print initial grid
  printf("Initial grid:\n");
  for (i = 0; i < GRIDSIZE; i++) {
    for (j = 0; j < GRIDSIZE; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }

  // Iterate for NUMGENS generations
  for (gen = 0; gen < NUMGENS; gen++) {
    // Calculate next generation
    for (i = 0; i < GRIDSIZE; i++) {
      for (j = 0; j < GRIDSIZE; j++) {
        alivecount = 0;
        // Count alive neighbors
        for (k = -1; k <= 1; k++) {
          for (l = -1; l <= 1; l++) {
            if (k == 0 && l == 0) continue; // Skip self
            if (i + k >= 0 && i + k < GRIDSIZE && j + l >= 0 && j + l < GRIDSIZE && grid[i + k][j + l] == ALIVE) {
              alivecount++;
            }
          }
        }
        // Apply Game of Life rules
        if (grid[i][j] == ALIVE) {
          if (alivecount < 2 || alivecount > 3) grid[i][j] = DEAD;
        } else if (alivecount == 3) grid[i][j] = ALIVE;
      }
    }

    // Print current generation
    printf("\nGeneration %d:\n", gen + 1);
    for (i = 0; i < GRIDSIZE; i++) {
      for (j = 0; j < GRIDSIZE; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }
  }

  return 0;
}