//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define  SIZE  5

int main(void) {
  int i, j, n, m, c, b[SIZE][SIZE], x[SIZE + 1], y[SIZE + 1];

  srand((unsigned)time(NULL));

  for (i = 0; i <= SIZE; i++) {
    x[i] = -1;
    y[i] = -1;
  }

  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      do {
        n = (rand() % (SIZE * SIZE)) + 1;
        c = 0;
        for (m = 0; m <= i; m++) {
          if (b[m][j] == n || b[i][m] == n) {
            c++;
          }
        }
        for (m = 0; m <= SIZE; m++) {
          if (x[m] == n || y[m] == n) {
            c++;
          }
        }
      } while (c > 0);

      b[i][j] = n;
      if (x[i] == -1) {
        x[i] = n;
      }
      if (y[j] == -1) {
        y[j] = n;
      }
    }
  }

  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      printf("%d ", b[i][j]);
    }
    printf("\n");
  }

  return 0;
}