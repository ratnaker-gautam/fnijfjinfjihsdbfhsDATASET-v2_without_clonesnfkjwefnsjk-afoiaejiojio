//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIM 100
#define P 0.5

int grid[DIM][DIM];
int visited[DIM][DIM];
int count;

void init_grid() {
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
      visited[i][j] = 0;
    }
  }
}

int dfs(int x, int y) {
  if (visited[x][y] || !grid[x][y]) {
    return 0;
  }

  visited[x][y] = 1;

  int count = 1;
  count += dfs(x - 1, y);
  count += dfs(x + 1, y);
  count += dfs(x, y - 1);
  count += dfs(x, y + 1);
  return count;
}

int main() {
  srand(time(NULL));
  init_grid();

  int max_count = 0;
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      if (!visited[i][j] && grid[i][j]) {
        int c = dfs(i, j);
        if (c > max_count) {
          max_count = c;
        }
      }
    }
  }

  printf("Maximum cluster size: %d\n", max_count);
  return 0;
}