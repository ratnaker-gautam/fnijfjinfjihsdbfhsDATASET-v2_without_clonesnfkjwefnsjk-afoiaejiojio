//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20
#define P 0.5

int grid[N][N];
int cluster[N][N];
int cluster_size[N * N];

void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < P * RAND_MAX) ? 1 : 0;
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

int get_cluster_id(int i, int j) {
  return i * N + j;
}

int find_parent(int i) {
  if (cluster[i / N][i % N] == i) {
    return i;
  } else {
    return find_parent(cluster[i / N][i % N]);
  }
}

void union_clusters(int i, int j) {
  int parent_i = find_parent(get_cluster_id(i, j));
  int parent_j = find_parent(get_cluster_id(i, j));
  if (parent_i != parent_j) {
    if (cluster_size[parent_i] < cluster_size[parent_j]) {
      cluster[i][j] = parent_j;
      cluster_size[parent_j] += cluster_size[parent_i];
    } else {
      cluster[i][j] = parent_i;
      cluster_size[parent_i] += cluster_size[parent_j];
    }
  }
}

void init_cluster() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      cluster[i][j] = get_cluster_id(i, j);
      cluster_size[get_cluster_id(i, j)] = 1;
    }
  }
}

void print_cluster() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", cluster[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  init_grid();
  print_grid();
  printf("\n");

  init_cluster();
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 1) {
        if (i > 0 && grid[i - 1][j] == 1) {
          union_clusters(i, j);
          union_clusters(i - 1, j);
        }
        if (j > 0 && grid[i][j - 1] == 1) {
          union_clusters(i, j);
          union_clusters(i, j - 1);
        }
      }
    }
  }

  print_cluster();
  printf("\n");

  int max_cluster_size = 0;
  for (int i = 0; i < N * N; i++) {
    max_cluster_size = fmax(max_cluster_size, cluster_size[i]);
  }

  printf("Maximum cluster size: %d\n", max_cluster_size);

  return 0;
}