//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: interoperable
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
    {0, 0, 0, 0, 8, 0, 0, 7, 9}};

  if (!solve(grid)) {
    printf("No solution exists\n");
    return 1;
  }

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}

int solve(int grid[N][N]) {
  int row, col;
  if (!find_unassigned_location(grid, &row, &col)) {
    return 1;
  }

  for (int num = 1; num <= N; num++) {
    if (is_safe(grid, row, col, num)) {
      grid[row][col] = num;
      if (solve(grid)) {
        return 1;
      }
      grid[row][col] = 0;
    }
  }

  return 0;
}

int find_unassigned_location(int grid[N][N], int *row, int *col) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        *row = i;
        *col = j;
        return 1;
      }
    }
  }

  return 0;
}

int is_safe(int grid[N][N], int row, int col, int num) {
  for (int i = 0; i < N; i++) {
    if (grid[i][col] == num) {
      return 0;
    }
  }

  for (int j = 0; j < N; j++) {
    if (grid[row][j] == num) {
      return 0;
    }
  }

  int box_row = row / sqrt(sqrt(N));
  int box_col = col / sqrt(sqrt(N));

  for (int i = box_row * sqrt(sqrt(N)); i < box_row * sqrt(sqrt(N)) + sqrt(sqrt(N));
       i++) {
    for (int j = box_col * sqrt(sqrt(N)); j < box_col * sqrt(sqrt(N)) + sqrt(sqrt(N));
         j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}