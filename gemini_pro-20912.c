//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define N 9

int main() {
  int grid[N][N] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
  };

  int solved = 0;

  while (!solved) {
    solved = 1;

    for (int row = 0; row < N; row++) {
      for (int col = 0; col < N; col++) {
        if (grid[row][col] == 0) {
          int possibilities[N] = {0};

          for (int i = 0; i < N; i++) {
            possibilities[i] = 1;
          }

          for (int i = 0; i < N; i++) {
            if (grid[row][i] != 0) {
              possibilities[grid[row][i] - 1] = 0;
            }
          }

          for (int i = 0; i < N; i++) {
            if (grid[i][col] != 0) {
              possibilities[grid[i][col] - 1] = 0;
            }
          }

          int box_row = row / 3;
          int box_col = col / 3;

          for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
            for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
              if (grid[i][j] != 0) {
                possibilities[grid[i][j] - 1] = 0;
              }
            }
          }

          int count = 0;
          int value = 0;

          for (int i = 0; i < N; i++) {
            if (possibilities[i]) {
              count++;
              value = i + 1;
            }
          }

          if (count == 1) {
            grid[row][col] = value;
            solved = 0;
          }
        }
      }
    }
  }

  for (int row = 0; row < N; row++) {
    for (int col = 0; col < N; col++) {
      printf("%d ", grid[row][col]);
    }
    printf("\n");
  }

  return 0;
}