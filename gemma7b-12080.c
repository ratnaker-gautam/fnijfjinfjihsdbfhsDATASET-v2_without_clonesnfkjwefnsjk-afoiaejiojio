//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Claude Shannon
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
  {0, 0, 0, 0, 0, 0, 0, 0, 0}};

  srand(time(NULL));

  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      board[i][j] = rand() % 9 + 1;
    }
  }

  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      if (board[i][j] == 0) {
        board[i][j] = rand() % 9 + 1;
      }
    }
  }

  // Solve the Sudoku
  solveSudoku(board);

  // Print the solution
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}

int solveSudoku(int board[MAX][MAX]) {
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      if (board[i][j] == 0) {
        for (int k = 0; k < MAX; k++) {
          if (board[k][j] != 0 && board[i][k] != 0 && board[k][j] != board[i][j]) {
            board[i][j] = board[k][j];
            if (solveSudoku(board) == 1) {
              return 1;
            } else {
              board[i][j] = 0;
            }
          }
        }
        return 0;
      }
    }
  }
  return 1;
}