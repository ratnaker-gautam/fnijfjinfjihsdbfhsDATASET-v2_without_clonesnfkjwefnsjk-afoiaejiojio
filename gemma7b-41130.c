//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  int board[20][20] = {{0}};
  int x, y, i, j, k, l, n;
  time_t t;

  // Seed the random number generator
  srand(time(NULL));

  // Initialize the board
  for (x = 0; x < 20; x++) {
    for (y = 0; y < 20; y++) {
      board[x][y] = rand() % 3;
    }
  }

  // Simulate life
  t = time(NULL);
  while (time(NULL) - t < 10) {
    for (i = 0; i < 20; i++) {
      for (j = 0; j < 20; j++) {
        n = 0;
        for (k = -1; k <= 1; k++) {
          for (l = -1; l <= 1; l++) {
            if (board[i + k][j + l] == 1) {
              n++;
            }
          }
        }
        if (board[i][j] == 1 && n < 2) {
          board[i][j] = 0;
        } else if (board[i][j] == 0 && n == 3) {
          board[i][j] = 1;
        }
      }
    }
    t = time(NULL);
  }

  // Print the board
  for (x = 0; x < 20; x++) {
    for (y = 0; y < 20; y++) {
      printf("%d ", board[x][y]);
    }
    printf("\n");
  }

  return 0;
}