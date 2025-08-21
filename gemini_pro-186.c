//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

// Grid dimensions
#define N 20
#define M 20

// Probability of a site being open
#define P 0.5

// Union-find data structure
int parent[N * M];
int rank[N * M];

// Initialize the union-find data structure
void init_uf() {
  for (int i = 0; i < N * M; i++) {
    parent[i] = i;
    rank[i] = 0;
  }
}

// Find the root of the tree containing the given site
int find(int site) {
  if (parent[site] == site) {
    return site;
  } else {
    return find(parent[site]);
  }
}

// Merge the two trees containing the given sites
void merge(int site1, int site2) {
  int root1 = find(site1);
  int root2 = find(site2);

  if (root1 == root2) {
    return;
  }

  if (rank[root1] > rank[root2]) {
    parent[root2] = root1;
  } else if (rank[root1] < rank[root2]) {
    parent[root1] = root2;
  } else {
    parent[root2] = root1;
    rank[root1]++;
  }
}

// Check if the given site is open
int is_open(int site) {
  return rand() < P * RAND_MAX;
}

// Simulate the percolation process
int main() {
  // Initialize the grid
  int grid[N][M];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      grid[i][j] = is_open(i * M + j);
    }
  }

  // Initialize the union-find data structure
  init_uf();

  // Iterate over the grid and merge adjacent open sites
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      if (grid[i][j]) {
        if (i > 0 && grid[i - 1][j]) {
          merge(i * M + j, (i - 1) * M + j);
        }
        if (j > 0 && grid[i][j - 1]) {
          merge(i * M + j, i * M + (j - 1));
        }
      }
    }
  }

  // Check if there is a path from the top to the bottom of the grid
  int top_root = find(0);
  int bottom_root = find(N * M - 1);

  if (top_root == bottom_root) {
    printf("Percolates!\n");
  } else {
    printf("Does not percolate!\n");
  }

  return 0;
}