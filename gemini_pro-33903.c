//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10
#define P 0.5

int grid[N][N];
int connected[N][N];

void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
      connected[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int is_connected(int i, int j) {
  return connected[i][j];
}

void connect(int i, int j) {
  if (!is_connected(i, j)) {
    connected[i][j] = 1;
    if (i > 0) connect(i - 1, j);
    if (i < N - 1) connect(i + 1, j);
    if (j > 0) connect(i, j - 1);
    if (j < N - 1) connect(i, j + 1);
  }
}

int main() {
  srand(time(NULL));
  init_grid();
  print_grid();
  for (int i = 0; i < N; i++) {
    if (grid[0][i]) connect(0, i);
  }
  int count = 0;
  for (int i = N - 1; i >= 0; i--) {
    for (int j = 0; j < N; j++) {
      if (is_connected(i, j)) count++;
    }
  }
  printf("Number of connected sites: %d\n", count);
  return 0;
}