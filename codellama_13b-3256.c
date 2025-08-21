//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define PERCOLATED 1
#define NOT_PERCOLATED 0

int grid[N][N];
int percolated = 0;

void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = NOT_PERCOLATED;
    }
  }
}

void open_site(int row, int col) {
  if (row >= 0 && row < N && col >= 0 && col < N) {
    grid[row][col] = PERCOLATED;
  }
}

void close_site(int row, int col) {
  if (row >= 0 && row < N && col >= 0 && col < N) {
    grid[row][col] = NOT_PERCOLATED;
  }
}

int is_percolated() {
  for (int i = 0; i < N; i++) {
    if (grid[i][0] == PERCOLATED) {
      return 1;
    }
  }
  return 0;
}

void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  init_grid();

  while (!percolated) {
    int row = rand() % N;
    int col = rand() % N;
    open_site(row, col);
    percolated = is_percolated();
  }

  print_grid();

  return 0;
}