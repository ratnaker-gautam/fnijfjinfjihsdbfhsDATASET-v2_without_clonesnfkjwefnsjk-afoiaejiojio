//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int main() {
  int grid[N][N], i, j, k, count;

  srand(time(NULL));

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 1) {
        count = 0;
        for (k = -1; k <= 1; k++) {
          if (i + k >= 0 && i + k < N) {
            count += grid[i + k][j];
          }
        }
        for (k = -1; k <= 1; k++) {
          if (j + k >= 0 && j + k < N) {
            count += grid[i][j + k];
          }
        }
        if (count == 0) {
          grid[i][j] = 2;
        }
      }
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 2) {
        printf("*\0");
      } else {
        printf(".\0");
      }
    }
    printf("\n");
  }

  return 0;
}