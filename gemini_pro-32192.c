//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000  // grid size
#define P 0.5  // probability of a site being open

// union-find data structure
int id[N*N];
int sz[N*N];

// initialize the union-find data structure
void init_uf() {
  for (int i = 0; i < N*N; i++) {
    id[i] = i;
    sz[i] = 1;
  }
}

// find the root of the tree containing p
int find(int p) {
  while (p != id[p]) {
    id[p] = id[id[p]];  // path compression
    p = id[p];
  }
  return p;
}

// unite the trees containing p and q
void unite(int p, int q) {
  int i = find(p);
  int j = find(q);
  if (i == j) return;  // already in the same tree
  if (sz[i] < sz[j]) {
    id[i] = j;
    sz[j] += sz[i];
  } else {
    id[j] = i;
    sz[i] += sz[j];
  }
}

// return true if the site at (i, j) is open
int is_open(int i, int j) {
  return drand48() < P;
}

// perform the percolation experiment
int main() {
  // initialize the random number generator
  srand48(time(NULL));

  // initialize the union-find data structure
  init_uf();

  // create a grid of sites
  int grid[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = is_open(i, j);
    }
  }

  // perform the percolation experiment
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) continue;  // site is closed
      if (i > 0 && grid[i-1][j] == 1) unite(i*N + j, (i-1)*N + j);  // connect to the site above
      if (i < N-1 && grid[i+1][j] == 1) unite(i*N + j, (i+1)*N + j);  // connect to the site below
      if (j > 0 && grid[i][j-1] == 1) unite(i*N + j, i*N + j-1);  // connect to the site to the left
      if (j < N-1 && grid[i][j+1] == 1) unite(i*N + j, i*N + j+1);  // connect to the site to the right
    }
  }

  // count the number of clusters
  int count = 0;
  for (int i = 0; i < N*N; i++) {
    if (id[i] == i) count++;
  }

  // print the number of clusters
  printf("Number of clusters: %d\n", count);

  return 0;
}