//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

void solveSudoku(int **grid) {
  int i, j, k, empty = 0;
  for (i = 0; i < MAX; i++) {
    for (j = 0; j < MAX; j++) {
      if (grid[i][j] == 0) {
        empty++;
      }
    }
  }

  if (empty == 0) {
    return;
  }

  for (k = 0; k < MAX; k++) {
    int rowSum[MAX] = {0};
    int colSum[MAX] = {0};
    int boxSum[MAX] = {0};

    for (i = 0; i < MAX; i++) {
      for (j = 0; j < MAX; j++) {
        if (grid[i][j] != 0) {
          rowSum[i] += grid[i][j];
          colSum[j] += grid[i][j];
          boxSum[k] += grid[i][j];
        }
      }
    }

    for (i = 0; i < MAX; i++) {
      for (j = 0; j < MAX; j++) {
        if (grid[i][j] == 0 && rowSum[i] == 9 && colSum[j] == 9 && boxSum[k] == 9) {
          grid[i][j] = 2;
        }
      }
    }
  }

  return;
}

int main() {
  int grid[MAX][MAX] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 0, 0},
    {8, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 4},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}};

  solveSudoku(grid);

  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}