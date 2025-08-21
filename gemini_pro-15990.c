//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100  // grid size

int grid[N][N];  // grid of open or closed sites
int cluster[N][N];  // cluster labels
int n_clusters;  // number of clusters

// open a site
void open_site(int i, int j) {
  if (grid[i][j] == 0) {
    grid[i][j] = 1;
    n_clusters++;
    cluster[i][j] = n_clusters;
  }
}

// check if a site is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// check if a site is part of a cluster
int is_clustered(int i, int j) {
  return cluster[i][j] > 0;
}

// get the cluster label of a site
int get_cluster_label(int i, int j) {
  return cluster[i][j];
}

// merge two clusters
void merge_clusters(int label1, int label2) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (cluster[i][j] == label2) {
        cluster[i][j] = label1;
      }
    }
  }
}

// count the number of clusters
int count_clusters() {
  return n_clusters;
}

// print the grid
void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// print the cluster labels
void print_clusters() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", cluster[i][j]);
    }
    printf("\n");
  }
}

// main function
int main() {
  // initialize the grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0;
      cluster[i][j] = 0;
    }
  }

  // open sites randomly
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (rand() % 100 < 50) {
        open_site(i, j);
      }
    }
  }

  // find the clusters
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (is_open(i, j) && !is_clustered(i, j)) {
        n_clusters++;
        cluster[i][j] = n_clusters;
        // find the connected sites
        for (int ii = i - 1; ii <= i + 1; ii++) {
          for (int jj = j - 1; jj <= j + 1; jj++) {
            if (ii >= 0 && ii < N && jj >= 0 && jj < N && is_open(ii, jj)) {
              if (cluster[ii][jj] > 0) {
                merge_clusters(cluster[ii][jj], cluster[i][j]);
              }
            }
          }
        }
      }
    }
  }

  // print the results
  printf("Number of clusters: %d\n", count_clusters());
  print_grid();
  print_clusters();

  return 0;
}