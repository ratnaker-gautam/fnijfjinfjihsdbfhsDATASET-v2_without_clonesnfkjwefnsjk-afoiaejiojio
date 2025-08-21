//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 100

// Probability of a site being open
#define P 0.5

// Initialize the grid
void init_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
    }
  }
}

// Print the grid
void print_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a site is open
int is_open(int grid[N][N], int i, int j) {
  return grid[i][j] == 1;
}

// Check if a site is on the boundary
int is_boundary(int i, int j) {
  return i == 0 || i == N - 1 || j == 0 || j == N - 1;
}

// Find the largest cluster
int find_largest_cluster(int grid[N][N]) {
  int max_cluster = 0;

  // Initialize the visited array
  int visited[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      visited[i][j] = 0;
    }
  }

  // Iterate over the grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      // If the site is open and has not been visited, find the size of the cluster
      if (is_open(grid, i, j) && !visited[i][j]) {
        int cluster_size = find_cluster_size(grid, visited, i, j);
        if (cluster_size > max_cluster) {
          max_cluster = cluster_size;
        }
      }
    }
  }

  return max_cluster;
}

// Find the size of a cluster
int find_cluster_size(int grid[N][N], int visited[N][N], int i, int j) {
  // If the site is not open or has been visited, return 0
  if (!is_open(grid, i, j) || visited[i][j]) {
    return 0;
  }

  // Mark the site as visited
  visited[i][j] = 1;

  // Find the size of the cluster by recursively calling this function on adjacent sites
  return 1 + find_cluster_size(grid, visited, i - 1, j) + find_cluster_size(grid, visited, i + 1, j) + find_cluster_size(grid, visited, i, j - 1) + find_cluster_size(grid, visited, i, j + 1);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  int grid[N][N];
  init_grid(grid);

  // Print the grid
  printf("Initial grid:\n");
  print_grid(grid);

  // Find the largest cluster
  int max_cluster = find_largest_cluster(grid);

  // Print the largest cluster size
  printf("Largest cluster size: %d\n", max_cluster);

  return 0;
}