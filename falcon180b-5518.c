//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int grid[ROWS][COLS];
int num_drops = 0;
double porosity = 0.5;

void init_grid() {
  srand(time(NULL));
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j] == 1) {
        printf("X ");
      } else {
        printf("_ ");
      }
    }
    printf("\n");
  }
}

int check_neighbors(int row, int col) {
  int count = 0;
  if (row > 0 && grid[row - 1][col] == 1) {
    count++;
  }
  if (col > 0 && grid[row][col - 1] == 1) {
    count++;
  }
  if (row < ROWS - 1 && grid[row + 1][col] == 1) {
    count++;
  }
  if (col < COLS - 1 && grid[row][col + 1] == 1) {
    count++;
  }
  return count;
}

void percolate_drop(int row, int col) {
  if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
    return;
  }
  if (grid[row][col] == 1) {
    return;
  }
  grid[row][col] = 1;
  num_drops++;
  if (check_neighbors(row, col) == 0) {
    percolate_drop(row - 1, col);
    percolate_drop(row + 1, col);
    percolate_drop(row, col - 1);
    percolate_drop(row, col + 1);
  }
}

int main() {
  init_grid();
  for (int i = 0; i < DROPS; i++) {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    percolate_drop(row, col);
  }
  print_grid();
  printf("Total drops: %d\n", num_drops);
  return 0;
}