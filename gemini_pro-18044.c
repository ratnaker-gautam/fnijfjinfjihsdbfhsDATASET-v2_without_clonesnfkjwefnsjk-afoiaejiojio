//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20
#define P 0.5927

int main() {
  int i, j, k, count;
  double p;
  int grid[N][N];

  srand(time(NULL));
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      p = ((double)rand() / (RAND_MAX));
      if (p < P) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 1) {
        count++;
        for (k = 0; k < N; k++) {
          if (grid[k][j] == 1) {
            count++;
          }
        }
        for (k = 0; k < N; k++) {
          if (grid[i][k] == 1) {
            count++;
          }
        }
        if (count >= 4) {
          grid[i][j] = 2;
        }
      }
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 2) {
        printf("*");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  return 0;
}