//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define GRID_SIZE 30
#define MAX_ITERATIONS 10000
#define PERCOLATION_THRESHOLD 0.6

typedef struct {
  int x, y;
} point;

int grid[GRID_SIZE][GRID_SIZE];

int main() {
  int i, j, k, iter, count, perc;
  srand(time(NULL));

  for (i = 0; i < GRID_SIZE; i++) {
    for (j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  for (iter = 0; iter < MAX_ITERATIONS; iter++) {
    count = 0;
    for (i = 0; i < GRID_SIZE; i++) {
      for (j = 0; j < GRID_SIZE; j++) {
        if (grid[i][j] == 1) {
          count++;
        }
      }
    }

    perc = (double)count / (GRID_SIZE * GRID_SIZE);

    if (perc >= PERCOLATION_THRESHOLD) {
      break;
    }

    point p;
    do {
      p.x = rand() % GRID_SIZE;
      p.y = rand() % GRID_SIZE;
    } while (grid[p.x][p.y] == 1);

    grid[p.x][p.y] = 1;
  }

  if (perc >= PERCOLATION_THRESHOLD) {
    printf("Percolation threshold reached after %d iterations.\n", iter);
  } else {
    printf("Percolation threshold not reached after %d iterations.\n", iter);
  }

  return 0;
}