//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

void solveSudoku(int **grid) {
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      if (grid[i][j] == 0) {
        for (int k = 0; k < MAX; k++) {
          if (grid[i][k] == grid[k][j] && grid[k][k] == 0) {
            grid[i][j] = k + 1;
            solveSudoku(grid);
            grid[i][j] = 0;
          }
        }
      }
    }
  }

  if (checkSudoku(grid)) {
    printf("Sudoku solution:\n");
    for (int i = 0; i < MAX; i++) {
      for (int j = 0; j < MAX; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("No solution found.\n");
  }
}

int checkSudoku(int **grid) {
  for (int i = 0; i < MAX; i++) {
    int rowSum[MAX] = {0};
    for (int j = 0; j < MAX; j++) {
      rowSum[grid[i][j]]++;
    }
    for (int k = 0; k < MAX; k++) {
      if (rowSum[k] > 1) {
        return 0;
      }
    }
  }

  for (int j = 0; j < MAX; j++) {
    int columnSum[MAX] = {0};
    for (int i = 0; i < MAX; i++) {
      columnSum[grid[i][j]]++;
    }
    for (int k = 0; k < MAX; k++) {
      if (columnSum[k] > 1) {
        return 0;
      }
    }
  }

  return 1;
}

int main() {
  int grid[MAX][MAX] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                           {6, 0, 0, 1, 9, 5, 0, 0, 0},
                           {0, 9, 8, 0, 0, 0, 0, 0, 0},
                           {8, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

  solveSudoku(grid);

  return 0;
}