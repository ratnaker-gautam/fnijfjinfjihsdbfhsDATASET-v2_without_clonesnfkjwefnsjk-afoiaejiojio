//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define N 9

int board[N][N];
int solved;

void print_board() {
  int i, j;
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

int is_valid(int row, int col, int val) {
  int i, j;
  for (i = 0; i < N; i++) {
    if (board[i][col] == val) {
      return 0;
    }
  }
  for (j = 0; j < N; j++) {
    if (board[row][j] == val) {
      return 0;
    }
  }
  int box_row = row / 3;
  int box_col = col / 3;
  for (i = 3 * box_row; i < 3 * box_row + 3; i++) {
    for (j = 3 * box_col; j < 3 * box_col + 3; j++) {
      if (board[i][j] == val) {
        return 0;
      }
    }
  }
  return 1;
}

void solve() {
  int row, col, val;
  for (row = 0; row < N; row++) {
    for (col = 0; col < N; col++) {
      if (board[row][col] == 0) {
        for (val = 1; val <= N; val++) {
          if (is_valid(row, col, val)) {
            board[row][col] = val;
            solve();
            if (solved) {
              return;
            }
            board[row][col] = 0;
          }
        }
        return;
      }
    }
  }
  solved = 1;
}

int main() {
  int i, j;
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      board[i][j] = 0;
    }
  }
  board[0][0] = 5;
  board[0][1] = 3;
  board[0][4] = 7;
  board[1][0] = 6;
  board[1][3] = 1;
  board[1][4] = 9;
  board[1][5] = 5;
  board[2][1] = 9;
  board[2][2] = 8;
  board[2][7] = 1;
  board[3][0] = 1;
  board[3][2] = 6;
  board[3][6] = 2;
  board[3][7] = 8;
  board[4][3] = 4;
  board[4][5] = 6;
  board[4][6] = 9;
  board[5][0] = 8;
  board[5][4] = 5;
  board[5][7] = 7;
  board[6][2] = 1;
  board[6][7] = 3;
  board[7][3] = 5;
  board[7][4] = 2;
  board[8][0] = 7;
  board[8][6] = 4;
  solved = 0;
  solve();
  print_board();
  return 0;
}