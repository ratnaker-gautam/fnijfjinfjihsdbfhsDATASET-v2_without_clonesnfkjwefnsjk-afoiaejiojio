//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100

int main() {
  int grid[ROWS][COLS];
  int next_grid[ROWS][COLS];
  int i, j;

  srand(time(NULL));

  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  while (1) {
    for (i = 0; i < ROWS; i++) {
      for (j = 0; j < COLS; j++) {
        int alive_neighbors = 0;
        int k, l;
        for (k = -1; k <= 1; k++) {
          for (l = -1; l <= 1; l++) {
            if (i + k >= 0 && i + k < ROWS && j + l >= 0 && j + l < COLS) {
              alive_neighbors += grid[i + k][j + l];
            }
          }
        }
        if (alive_neighbors == 3) {
          next_grid[i][j] = 1;
        } else if (grid[i][j] == 1 && (alive_neighbors == 2 || alive_neighbors == 3)) {
          next_grid[i][j] = 1;
        } else {
          next_grid[i][j] = 0;
        }
      }
    }

    for (i = 0; i < ROWS; i++) {
      for (j = 0; j < COLS; j++) {
        grid[i][j] = next_grid[i][j];
      }
    }

    printf("Generation %d:\n", (int)time(NULL));
    for (i = 0; i < ROWS; i++) {
      for (j = 0; j < COLS; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }
    printf("\n");
  }

  return 0;
}