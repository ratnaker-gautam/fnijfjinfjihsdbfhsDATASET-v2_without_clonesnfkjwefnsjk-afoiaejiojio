//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int grid[N][N];
int visited[N][N];
int cluster_size[N*N];
int num_clusters;

void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P);
      visited[i][j] = 0;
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

int get_cluster_size(int i, int j) {
  if (visited[i][j] || !grid[i][j]) {
    return 0;
  }
  visited[i][j] = 1;
  int size = 1;
  if (i > 0) {
    size += get_cluster_size(i-1, j);
  }
  if (i < N-1) {
    size += get_cluster_size(i+1, j);
  }
  if (j > 0) {
    size += get_cluster_size(i, j-1);
  }
  if (j < N-1) {
    size += get_cluster_size(i, j+1);
  }
  return size;
}

void find_clusters() {
  num_clusters = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (!visited[i][j] && grid[i][j]) {
        cluster_size[num_clusters++] = get_cluster_size(i, j);
      }
    }
  }
}

void print_clusters() {
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d: %d\n", i, cluster_size[i]);
  }
}

int main() {
  srand(time(NULL));
  init_grid();
  print_grid();
  find_clusters();
  print_clusters();
  return 0;
}