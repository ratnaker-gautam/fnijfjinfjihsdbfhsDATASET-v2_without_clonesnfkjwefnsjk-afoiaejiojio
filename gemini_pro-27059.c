//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int main(void) {
  int grid[N][N], connected[N][N];
  int i, j, k, l, count, max_count = 0;
  srand(time(NULL));

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = rand() < P * RAND_MAX;
      connected[i][j] = 0;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] && !connected[i][j]) {
        count = 0;
        for (k = i - 1; k <= i + 1; k++) {
          for (l = j - 1; l <= j + 1; l++) {
            if (k >= 0 && k < N && l >= 0 && l < N && connected[k][l]) {
              count++;
            }
          }
        }
        if (count > 0) {
          for (k = i - 1; k <= i + 1; k++) {
            for (l = j - 1; l <= j + 1; l++) {
              if (k >= 0 && k < N && l >= 0 && l < N) {
                connected[k][l] = 1;
              }
            }
          }
        } else {
          connected[i][j] = 1;
        }
      }
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (connected[i][j]) {
        count++;
      }
    }
  }

  if (count > max_count) {
    max_count = count;
  }

  printf("Maximum number of connected cells: %d\n", max_count);

  return 0;
}