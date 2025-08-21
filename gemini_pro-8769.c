//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9

int grid[N][N];
int possibilities[N][N][N+1];

void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int is_valid(int row, int col, int val) {
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == val || grid[i][col] == val) {
      return 0;
    }
  }

  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (grid[i][j] == val) {
        return 0;
      }
    }
  }

  return 1;
}

void solve() {
  int num_empty = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        num_empty++;
      }
    }
  }

  if (num_empty == 0) {
    return;
  }

  int best_row = -1, best_col = -1, best_possibilities = N+1;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        int num_possibilities = 0;
        for (int val = 1; val <= N; val++) {
          if (is_valid(i, j, val)) {
            possibilities[i][j][num_possibilities++] = val;
          }
        }
        if (num_possibilities < best_possibilities) {
          best_row = i;
          best_col = j;
          best_possibilities = num_possibilities;
        }
      }
    }
  }

  for (int i = 0; i < best_possibilities; i++) {
    int val = possibilities[best_row][best_col][i];
    grid[best_row][best_col] = val;
    solve();
    grid[best_row][best_col] = 0;
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = rand() % N + 1;
    }
  }

  print_grid();

  solve();

  print_grid();

  return 0;
}