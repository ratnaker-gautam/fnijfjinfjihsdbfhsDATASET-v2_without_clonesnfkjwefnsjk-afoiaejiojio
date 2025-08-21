//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define N_STEPS 10000
#define DENSITY 0.5
#define DEBUG 0

void init_grid(int grid[ROWS][COLS]) {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      grid[i][j] = 0;
    }
  }
}

void print_grid(int grid[ROWS][COLS]) {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (grid[i][j] == 1) {
        printf("*");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void percolate(int grid[ROWS][COLS], int row, int col) {
  int i, j, count = 0;
  if (DEBUG) {
    printf("Percolating at (%d,%d)\n", row, col);
  }
  if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
    return;
  }
  if (grid[row][col] == 1) {
    count++;
  }
  if (count >= 3) {
    grid[row][col] = 1;
  } else if (count == 1) {
    grid[row][col] = 2;
  }
}

int main() {
  int grid[ROWS][COLS] = {0};
  int row, col;
  srand(time(NULL));
  init_grid(grid);
  for (int i = 0; i < N_STEPS; i++) {
    row = rand() % ROWS;
    col = rand() % COLS;
    if (DEBUG) {
      printf("Randomly selecting (%d,%d)\n", row, col);
    }
    percolate(grid, row, col);
  }
  print_grid(grid);
  return 0;
}