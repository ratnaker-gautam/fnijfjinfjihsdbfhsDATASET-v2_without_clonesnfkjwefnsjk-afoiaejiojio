//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10  // grid size

int grid[N][N];  // grid of open (1) or closed (0) cells

void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void open_cell(int i, int j) {
  if (i >= 0 && i < N && j >= 0 && j < N && grid[i][j] == 0) {
    grid[i][j] = 1;
    open_cell(i - 1, j);  // open cell above
    open_cell(i + 1, j);  // open cell below
    open_cell(i, j - 1);  // open cell to the left
    open_cell(i, j + 1);  // open cell to the right
  }
}

int main() {
  srand(time(NULL));

  // initialize grid to all closed cells
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }

  // open a random number of cells
  int num_open = N * N / 2;
  for (int i = 0; i < num_open; i++) {
    int x = rand() % N;
    int y = rand() % N;
    open_cell(x, y);
  }

  // print the grid
  print_grid();

  return 0;
}