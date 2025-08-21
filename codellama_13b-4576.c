//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GRID_SIZE 100

void fill_grid(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
  for (int i = 0; i < MAX_GRID_SIZE; i++) {
    for (int j = 0; j < MAX_GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print_grid(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
  for (int i = 0; i < MAX_GRID_SIZE; i++) {
    for (int j = 0; j < MAX_GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int percolate(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
  int top_row = 0, bottom_row = MAX_GRID_SIZE - 1, left_col = 0, right_col = MAX_GRID_SIZE - 1;
  int total_open = 0, total_blocked = 0;

  while (top_row < bottom_row) {
    for (int i = left_col; i <= right_col; i++) {
      if (grid[top_row][i] == 0) {
        total_open++;
      } else {
        total_blocked++;
      }
    }
    top_row++;

    for (int i = left_col; i <= right_col; i++) {
      if (grid[bottom_row][i] == 0) {
        total_open++;
      } else {
        total_blocked++;
      }
    }
    bottom_row--;

    for (int i = top_row; i <= bottom_row; i++) {
      if (grid[i][left_col] == 0) {
        total_open++;
      } else {
        total_blocked++;
      }
    }
    left_col++;

    for (int i = top_row; i <= bottom_row; i++) {
      if (grid[i][right_col] == 0) {
        total_open++;
      } else {
        total_blocked++;
      }
    }
    right_col--;
  }

  return total_open > 0 ? 1 : 0;
}

int main() {
  int grid[MAX_GRID_SIZE][MAX_GRID_SIZE];
  srand(time(NULL));
  fill_grid(grid);
  print_grid(grid);
  printf("Percolation result: %d\n", percolate(grid));
  return 0;
}