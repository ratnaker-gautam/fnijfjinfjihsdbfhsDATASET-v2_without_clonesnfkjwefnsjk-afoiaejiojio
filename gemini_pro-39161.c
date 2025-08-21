//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIM 100

// Union-find data structure
int parent[DIM*DIM];
int rank[DIM*DIM];

// Initialize the union-find data structure
void init_uf() {
  for (int i = 0; i < DIM*DIM; i++) {
    parent[i] = i;
    rank[i] = 0;
  }
}

// Find the root of the tree containing i
int find(int i) {
  if (parent[i] == i) {
    return i;
  } else {
    return parent[i] = find(parent[i]);
  }
}

// Union the trees containing i and j
void unite(int i, int j) {
  int root_i = find(i);
  int root_j = find(j);

  if (root_i == root_j) {
    return;
  }

  if (rank[root_i] < rank[root_j]) {
    parent[root_i] = root_j;
  } else if (rank[root_i] > rank[root_j]) {
    parent[root_j] = root_i;
  } else {
    parent[root_j] = root_i;
    rank[root_i]++;
  }
}

// Percolation model
int grid[DIM][DIM];

// Initialize the percolation model
void init_grid() {
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Check if the system percolates
int percolates() {
  init_uf();

  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      if (grid[i][j] == 1) {
        // Check if the site is on the top or bottom boundary
        if (i == 0 || i == DIM-1) {
          return 1;
        }

        // Check if the site is connected to any of its neighbors
        if (i > 0 && grid[i-1][j] == 1) {
          unite(i*DIM + j, (i-1)*DIM + j);
        }
        if (i < DIM-1 && grid[i+1][j] == 1) {
          unite(i*DIM + j, (i+1)*DIM + j);
        }
        if (j > 0 && grid[i][j-1] == 1) {
          unite(i*DIM + j, i*DIM + (j-1));
        }
        if (j < DIM-1 && grid[i][j+1] == 1) {
          unite(i*DIM + j, i*DIM + (j+1));
        }
      }
    }
  }

  // Check if the top and bottom boundaries are connected
  for (int i = 0; i < DIM; i++) {
    if (find(i) == find(DIM*DIM - 1)) {
      return 1;
    }
  }

  return 0;
}

int main() {
  srand(time(NULL));

  init_grid();
  int num_open_sites = 0;

  // Gradually open sites until the system percolates
  while (!percolates()) {
    int i = rand() % DIM;
    int j = rand() % DIM;

    if (grid[i][j] == 0) {
      grid[i][j] = 1;
      num_open_sites++;
    }
  }

  printf("The system percolates with %d open sites.\n", num_open_sites);

  return 0;
}