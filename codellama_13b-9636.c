//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define EMPTY 0

int board[N][N];
int num_solutions = 0;

void print_board(int board[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

void random_init(int board[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      board[i][j] = rand() % 9 + 1;
    }
  }
}

void print_solution(int board[N][N]) {
  printf("Solution %d:\n", num_solutions++);
  print_board(board);
  printf("\n");
}

void solve(int board[N][N], int row, int col) {
  if (row == N) {
    print_solution(board);
    return;
  }

  for (int i = 0; i < N; i++) {
    if (board[row][i] == EMPTY) {
      for (int j = 0; j < N; j++) {
        if (board[j][col] == EMPTY) {
          board[row][i] = j + 1;
          board[j][col] = i + 1;
          solve(board, row + 1, (col + 1) % N);
          board[row][i] = EMPTY;
          board[j][col] = EMPTY;
        }
      }
    }
  }
}

int main() {
  srand(time(NULL));
  random_init(board);
  solve(board, 0, 0);
  return 0;
}