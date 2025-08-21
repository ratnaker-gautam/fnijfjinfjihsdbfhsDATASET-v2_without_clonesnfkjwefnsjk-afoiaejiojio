//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

int main() {
  int board[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  int i, j, k, l, num, attempts = 0;
  srand(time(NULL));

  for (i = 0; i < MAX; i++) {
    for (j = 0; j < MAX; j++) {
      board[i][j] = rand() % 9 + 1;
    }
  }

  do {
    for (i = 0; i < MAX; i++) {
      for (j = 0; j < MAX; j++) {
        int valid = 0;
        for (k = 0; k < MAX; k++) {
          if (board[i][k] == board[i][j] && k != j) {
            valid = 1;
          }
        }
        for (l = 0; l < MAX; l++) {
          if (board[k][l] == board[i][j] && k != i) {
            valid = 1;
          }
        }
        if (!valid) {
          board[i][j] = 0;
        }
      }
    }
    attempts++;
  } while (Sudoku(board) == 0);

  printf("The solution to the Sudoku is:\n");
  for (i = 0; i < MAX; i++) {
    for (j = 0; j < MAX; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  printf("Number of attempts: %d\n", attempts);

  return 0;
}

int Sudoku(int **board) {
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }

  return 1;
}