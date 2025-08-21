//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int grid[N][N];
int visited[N][N];

void generate_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = rand() % 2;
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

int dfs(int x, int y) {
  if (x < 0 || x >= N || y < 0 || y >= N) return 0;
  if (visited[x][y]) return 0;
  visited[x][y] = 1;

  if (grid[x][y] == 0) return 0;
  
  int count = 1;
  count += dfs(x-1, y);
  count += dfs(x+1, y);
  count += dfs(x, y-1);
  count += dfs(x, y+1);

  return count;
}

int main() {
  srand(time(NULL));
  generate_grid();

  int max_cluster_size = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      int cluster_size = dfs(i, j);
      if (cluster_size > max_cluster_size) max_cluster_size = cluster_size;
    }
  }

  printf("The size of the largest cluster is %d\n", max_cluster_size);
  return 0;
}