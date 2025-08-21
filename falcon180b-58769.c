//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define N_ITER 100

int grid[SIZE][SIZE];
int n_filled;

void init() {
  int i, j;
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      grid[i][j] = 0;
    }
  }
  n_filled = 0;
}

int is_valid(int x, int y) {
  if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
    return 0;
  }
  return 1;
}

int count_neighbors(int x, int y) {
  int count = 0;
  if (grid[x - 1][y] == 1) {
    count++;
  }
  if (grid[x + 1][y] == 1) {
    count++;
  }
  if (grid[x][y - 1] == 1) {
    count++;
  }
  if (grid[x][y + 1] == 1) {
    count++;
  }
  return count;
}

void percolate(int x, int y) {
  grid[x][y] = 1;
  n_filled++;
  if (x > 0 && grid[x - 1][y] == 0) {
    percolate(x - 1, y);
  }
  if (x < SIZE - 1 && grid[x + 1][y] == 0) {
    percolate(x + 1, y);
  }
  if (y > 0 && grid[x][y - 1] == 0) {
    percolate(x, y - 1);
  }
  if (y < SIZE - 1 && grid[x][y + 1] == 0) {
    percolate(x, y + 1);
  }
}

int main() {
  srand(time(NULL));
  init();
  int x, y;
  while (n_filled < SIZE * SIZE) {
    x = rand() % SIZE;
    y = rand() % SIZE;
    if (is_valid(x, y) && grid[x][y] == 0) {
      int n_neighbors = count_neighbors(x, y);
      if (n_neighbors == 1 || n_neighbors == 2) {
        percolate(x, y);
      }
    }
  }
  printf("Percolation completed!\n");
  return 0;
}