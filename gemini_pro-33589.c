//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

int main(void) {
  int board[5][5];
  int called[76];
  int i, j, k, l, m, n;

  srand(time(NULL));

  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      board[i][j] = 0;
    }
  }

  for (i = 0; i < 76; i++) {
    called[i] = FALSE;
  }

  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      do {
        k = rand() % 76;
      } while (called[k] || board[i][j] != 0);
      board[i][j] = k + 1;
      called[k] = TRUE;
    }
  }

  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      printf("%2d ", board[i][j]);
    }
    printf("\n");
  }

  while (TRUE) {
    printf("Enter a number: ");
    scanf("%d", &m);

    if (m < 1 || m > 76) {
      printf("Invalid number\n");
      continue;
    }

    for (i = 0; i < 5; i++) {
      for (j = 0; j < 5; j++) {
        if (board[i][j] == m) {
          board[i][j] = 0;

          for (k = 0; k < 5; k++) {
            if (board[k][j] == 0) {
              break;
            }
          }

          if (k == 5) {
            printf("Bingo!\n");
            return 0;
          }

          for (l = 0; l < 5; l++) {
            if (board[i][l] == 0) {
              break;
            }
          }

          if (l == 5) {
            printf("Bingo!\n");
            return 0;
          }

          for (n = 0; n < 5; n++) {
            if (board[n][n] == 0) {
              break;
            }
          }

          if (n == 5) {
            printf("Bingo!\n");
            return 0;
          }

          for (n = 0; n < 5; n++) {
            if (board[4 - n][n] == 0) {
              break;
            }
          }

          if (n == 5) {
            printf("Bingo!\n");
            return 0;
          }
        }
      }
    }

    printf("No bingo yet\n");
  }

  return 0;
}