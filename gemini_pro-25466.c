//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 50

int grid[GRID_SIZE][GRID_SIZE];
int visited[GRID_SIZE][GRID_SIZE];
int cluster_sizes[GRID_SIZE * GRID_SIZE];
int num_clusters;
int max_cluster_size;

void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
      visited[i][j] = 0;
    }
  }
}

int is_valid(int i, int j) {
  return i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE;
}

void dfs(int i, int j, int cluster_id) {
  if (!is_valid(i, j) || visited[i][j] || grid[i][j] == 0) {
    return;
  }

  visited[i][j] = 1;
  cluster_sizes[cluster_id]++;

  dfs(i - 1, j, cluster_id);
  dfs(i + 1, j, cluster_id);
  dfs(i, j - 1, cluster_id);
  dfs(i, j + 1, cluster_id);
}

void find_clusters() {
  num_clusters = 0;
  max_cluster_size = 0;

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (!visited[i][j] && grid[i][j] == 1) {
        dfs(i, j, num_clusters);
        num_clusters++;
        if (cluster_sizes[num_clusters - 1] > max_cluster_size) {
          max_cluster_size = cluster_sizes[num_clusters - 1];
        }
      }
    }
  }
}

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void print_visited() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", visited[i][j]);
    }
    printf("\n");
  }
}

void print_cluster_sizes() {
  printf("Number of clusters: %d\n", num_clusters);
  printf("Max cluster size: %d\n", max_cluster_size);
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster size: %d\n", cluster_sizes[i]);
  }
}

int main() {
  srand(time(NULL));

  initialize_grid();

  find_clusters();

  print_grid();
  printf("\n");
  print_visited();
  printf("\n");
  print_cluster_sizes();

  return 0;
}