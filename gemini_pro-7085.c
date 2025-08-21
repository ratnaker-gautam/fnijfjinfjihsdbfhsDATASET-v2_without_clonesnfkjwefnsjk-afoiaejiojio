//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100  // Grid size
#define P 0.5 // Probability of a site being open

// Grid of sites
int grid[N][N];

// Function to generate a random grid
void generate_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a site is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Function to check if a site is connected to the top of the grid
int is_connected_to_top(int i, int j) {
  if (i == 0) {
    return is_open(i, j);
  }
  return is_connected_to_top(i - 1, j) && is_open(i, j);
}

// Function to check if a site is connected to the bottom of the grid
int is_connected_to_bottom(int i, int j) {
  if (i == N - 1) {
    return is_open(i, j);
  }
  return is_connected_to_bottom(i + 1, j) && is_open(i, j);
}

// Function to check if the grid percolates
int percolates() {
  for (int j = 0; j < N; j++) {
    if (is_connected_to_top(0, j) && is_connected_to_bottom(N - 1, j)) {
      return 1;
    }
  }
  return 0;
}

int main() {
  // Initialize random seed
  srand(time(NULL));

  // Generate a random grid
  generate_grid();

  // Print the grid
  print_grid();

  // Check if the grid percolates
  int does_percolate = percolates();

  // Print the result
  printf("Does the grid percolate? %s\n", does_percolate ? "Yes" : "No");

  return 0;
}