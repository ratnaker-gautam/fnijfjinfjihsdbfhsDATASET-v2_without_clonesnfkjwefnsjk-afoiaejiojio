//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 256

int main() {
  int grid[SIZE][SIZE];
  int newgrid[SIZE][SIZE];
  int i, j, k, l, neighbors;

  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  while (1) {
    for (i = 0; i < SIZE; i++) {
      for (j = 0; j < SIZE; j++) {
        neighbors = 0;
        for (k = i - 1; k <= i + 1; k++) {
          for (l = j - 1; l <= j + 1; l++) {
            if (k >= 0 && k < SIZE && l >= 0 && l < SIZE && grid[k][l]) {
              neighbors++;
            }
          }
        }
        if (grid[i][j]) {
          neighbors--;
        }
        if (neighbors == 3 || (grid[i][j] && neighbors == 2)) {
          newgrid[i][j] = 1;
        } else {
          newgrid[i][j] = 0;
        }
      }
    }
    memcpy(grid, newgrid, sizeof(grid));
    printf("\033[H\033[J");
    for (i = 0; i < SIZE; i++) {
      for (j = 0; j < SIZE; j++) {
        if (grid[i][j]) {
          printf("██");
        } else {
          printf("░░");
        }
      }
      printf("\n");
    }
    usleep(100000);
  }

  return 0;
}