//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 100 // Lattice size
#define P 0.59274601  // Percolation threshold for a square lattice

// Lattice of occupation states
int lattice[N][N];

// Function to initialize the lattice
void init_lattice() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      lattice[i][j] = 0; // Initially, all sites are unoccupied
    }
  }
}

// Function to perform a single Monte Carlo step
void monte_carlo_step() {
  // Randomly select a site
  int i = rand() % N;
  int j = rand() % N;

  // If the site is unoccupied, occupy it with probability P
  if (lattice[i][j] == 0 && (double)rand() / RAND_MAX < P) {
    lattice[i][j] = 1;
  }
}

// Function to check if the system percolates
int check_percolation() {
  // Initialize a visited array to track which sites have been visited
  int visited[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      visited[i][j] = 0;
    }
  }

  // Perform a depth-first search starting from the top row
  for (int j = 0; j < N; j++) {
    if (lattice[0][j] == 1) {
      dfs(0, j, visited);
    }
  }

  // Check if any site in the bottom row has been visited
  for (int j = 0; j < N; j++) {
    if (visited[N - 1][j] == 1) {
      return 1; // System percolates
    }
  }

  return 0; // System does not percolate
}

// Depth-first search function
void dfs(int i, int j, int visited[][N]) {
  // Mark the current site as visited
  visited[i][j] = 1;

  // Recursively visit neighboring sites
  if (i > 0 && lattice[i - 1][j] == 1 && visited[i - 1][j] == 0) {
    dfs(i - 1, j, visited);
  }
  if (i < N - 1 && lattice[i + 1][j] == 1 && visited[i + 1][j] == 0) {
    dfs(i + 1, j, visited);
  }
  if (j > 0 && lattice[i][j - 1] == 1 && visited[i][j - 1] == 0) {
    dfs(i, j - 1, visited);
  }
  if (j < N - 1 && lattice[i][j + 1] == 1 && visited[i][j + 1] == 0) {
    dfs(i, j + 1, visited);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the lattice
  init_lattice();

  // Perform Monte Carlo steps until the system percolates
  int steps = 0;
  while (!check_percolation()) {
    monte_carlo_step();
    steps++;
  }

  // Print the number of steps required for percolation
  printf("Percolation threshold reached after %d steps\n", steps);

  return 0;
}