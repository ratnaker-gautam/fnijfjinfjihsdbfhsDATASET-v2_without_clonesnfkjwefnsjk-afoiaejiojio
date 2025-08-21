//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: retro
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

  time_t t;
  t = time(NULL);

  solve_sudoku(board);

  t = time(NULL) - t;
  printf("Time taken: %d seconds\n", t);

  return 0;
}

void solve_sudoku(int **board) {
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      if (board[i][j] == 0) {
        for (int k = 0; k < MAX; k++) {
          if (board[i][k] == 0 && board[k][j] == 0) {
            board[i][j] = 2;
            solve_sudoku(board);
            board[i][j] = 0;
          }
        }
      }
    }
  }

  if (is_sudoku_solved(board)) {
    return;
  } else {
    return solve_sudoku(board);
  }
}

int is_sudoku_solved(int **board) {
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }

  return 1;
}