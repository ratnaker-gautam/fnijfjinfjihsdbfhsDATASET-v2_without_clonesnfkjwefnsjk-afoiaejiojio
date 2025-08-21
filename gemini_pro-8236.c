//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 100

// Probability of a site being open
#define P 0.5

// Percolation threshold
#define THRESHOLD 0.5927

// Union-find data structure
int id[N*N];
int sz[N*N];

// Initialize the union-find data structure
void init_uf() {
  for (int i = 0; i < N*N; i++) {
    id[i] = i;
    sz[i] = 1;
  }
}

// Find the root of the tree containing p
int root(int p) {
  while (p != id[p]) {
    id[p] = id[id[p]];
    p = id[p];
  }
  return p;
}

// Merge the trees containing p and q
void merge(int p, int q) {
  int i = root(p);
  int j = root(q);
  if (i == j) return;
  if (sz[i] < sz[j]) {
    id[i] = j;
    sz[j] += sz[i];
  } else {
    id[j] = i;
    sz[i] += sz[j];
  }
}

// Generate a random grid
void generate_grid(int grid[N][N]) {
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

// Simulate percolation
int simulate_percolation(int grid[N][N]) {
  // Initialize the union-find data structure
  init_uf();

  // Loop over the grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      // If the site is open
      if (grid[i][j] == 1) {
        // Merge the site with its neighbors
        if (i > 0 && grid[i-1][j] == 1) merge(i*N+j, (i-1)*N+j);
        if (i < N-1 && grid[i+1][j] == 1) merge(i*N+j, (i+1)*N+j);
        if (j > 0 && grid[i][j-1] == 1) merge(i*N+j, i*N+(j-1));
        if (j < N-1 && grid[i][j+1] == 1) merge(i*N+j, i*N+(j+1));
      }
    }
  }

  // Check if the top and bottom rows are connected
  int top = root(0);
  int bottom = root(N*N-1);
  return top == bottom;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random grid
  int grid[N][N];
  generate_grid(grid);

  // Print the grid
  print_grid(grid);

  // Simulate percolation
  int percolation = simulate_percolation(grid);

  // Print the percolation result
  printf("Percolation: %s\n", percolation ? "yes" : "no");

  return 0;
}