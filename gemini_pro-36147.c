//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int grid[N][N];
int open[N][N];

// Open a site with probability p.
void open_site(int i, int j) {
  if (drand48() < P) {
    grid[i][j] = 1;
  }
}

// Check if a site is open.
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Perform a depth-first search to find all open sites that are connected to the
// site at (i, j).
void dfs(int i, int j) {
  if (!is_open(i, j)) {
    return;
  }

  open[i][j] = 1;

  // Recursively explore all adjacent sites.
  if (i > 0) {
    dfs(i - 1, j);
  }
  if (i < N - 1) {
    dfs(i + 1, j);
  }
  if (j > 0) {
    dfs(i, j - 1);
  }
  if (j < N - 1) {
    dfs(i, j + 1);
  }
}

// Check if there is a path of open sites from the top to the bottom of the grid.
int percolates() {
  // Open the top row of sites.
  for (int j = 0; j < N; j++) {
    open_site(0, j);
  }

  // Perform depth-first search from each open site in the top row.
  for (int j = 0; j < N; j++) {
    if (is_open(0, j)) {
      dfs(0, j);
    }
  }

  // Check if any open sites reach the bottom row.
  for (int j = 0; j < N; j++) {
    if (open[N - 1][j]) {
      return 1;
    }
  }

  return 0;
}

int main() {
  // Seed the random number generator.
  srand48(time(NULL));

  // Open sites randomly.
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      open_site(i, j);
    }
  }

  // Check if the grid percolates.
  if (percolates()) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}