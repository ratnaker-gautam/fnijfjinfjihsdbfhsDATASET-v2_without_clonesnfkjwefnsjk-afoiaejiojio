//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Grid dimensions
#define N 100
#define M 100

// Probability of a cell being open
#define P 0.5

// Data structure for a cell
typedef struct cell {
  bool open;
  int cluster;
} cell;

// Data structure for the grid
typedef struct grid {
  cell cells[N][M];
  int num_clusters;
} grid;

// Function to initialize the grid
void init_grid(grid *g) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      g->cells[i][j].open = (rand() < (RAND_MAX * P));
      g->cells[i][j].cluster = 0;
    }
  }
}

// Function to print the grid
void print_grid(grid *g) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      printf("%c", g->cells[i][j].open ? 'O' : ' ');
    }
    printf("\n");
  }
}

// Function to check if a cell is open
bool is_open(grid *g, int i, int j) {
  return g->cells[i][j].open;
}

// Function to find the cluster of a cell
int find_cluster(grid *g, int i, int j) {
  return g->cells[i][j].cluster;
}

// Function to set the cluster of a cell
void set_cluster(grid *g, int i, int j, int cluster) {
  g->cells[i][j].cluster = cluster;
}

// Function to perform a depth-first search starting from a given cell
void dfs(grid *g, int i, int j, int cluster) {
  if (!is_open(g, i, j)) {
    return;
  }

  if (find_cluster(g, i, j) != 0) {
    return;
  }

  set_cluster(g, i, j, cluster);

  if (i > 0) {
    dfs(g, i - 1, j, cluster);
  }

  if (i < N - 1) {
    dfs(g, i + 1, j, cluster);
  }

  if (j > 0) {
    dfs(g, i, j - 1, cluster);
  }

  if (j < M - 1) {
    dfs(g, i, j + 1, cluster);
  }
}

// Function to count the number of clusters in the grid
int count_clusters(grid *g) {
  int num_clusters = 0;

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      if (find_cluster(g, i, j) == 0) {
        dfs(g, i, j, ++num_clusters);
      }
    }
  }

  return num_clusters;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the grid
  grid g;
  init_grid(&g);

  // Print the grid
  printf("Initial grid:\n");
  print_grid(&g);

  // Perform percolation and count the number of clusters
  int num_clusters = count_clusters(&g);

  // Print the grid with clusters
  printf("\nGrid with clusters:\n");
  print_grid(&g);

  // Print the number of clusters
  printf("\nNumber of clusters: %d\n", num_clusters);

  return 0;
}