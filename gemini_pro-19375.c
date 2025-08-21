//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // grid size
#define P 0.5 // percolation probability

struct cell {
  int open;
  int cluster;
};

struct cluster {
  int size;
  int root;
};

struct cell grid[N][N];
struct cluster clusters[N*N];
int cluster_count;

int find_root(int cluster) {
  if (clusters[cluster].root != cluster)
    clusters[cluster].root = find_root(clusters[cluster].root);
  return clusters[cluster].root;
}

void join_clusters(int cluster1, int cluster2) {
  int root1 = find_root(cluster1);
  int root2 = find_root(cluster2);
  if (root1 != root2) {
    if (clusters[root1].size > clusters[root2].size) {
      clusters[root2].root = root1;
      clusters[root1].size += clusters[root2].size;
    } else {
      clusters[root1].root = root2;
      clusters[root2].size += clusters[root1].size;
    }
  }
}

int main() {
  srand(time(NULL));

  // initialize grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j].open = rand() < P * RAND_MAX;
      grid[i][j].cluster = -1;
    }
  }

  // initialize clusters
  for (int i = 0; i < N * N; i++) {
    clusters[i].size = 1;
    clusters[i].root = i;
  }

  // find clusters
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j].open) {
        // check if there is a cluster above or to the left
        int cluster = -1;
        if (i > 0 && grid[i - 1][j].open)
          cluster = grid[i - 1][j].cluster;
        if (j > 0 && grid[i][j - 1].open)
          cluster = grid[i][j - 1].cluster;
        // if no cluster, create a new one
        if (cluster == -1)
          cluster = cluster_count++;
        // assign cluster to current cell
        grid[i][j].cluster = cluster;
        // join clusters if necessary
        if (i > 0 && grid[i - 1][j].open)
          join_clusters(cluster, grid[i - 1][j].cluster);
        if (j > 0 && grid[i][j - 1].open)
          join_clusters(cluster, grid[i][j - 1].cluster);
      }
    }
  }

  // print grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%c ", grid[i][j].open ? 'O' : 'X');
    }
    printf("\n");
  }

  return 0;
}