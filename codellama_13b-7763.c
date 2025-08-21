//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
// Percolation Simulator in a shape shifting style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 100
#define P 0.5

// Function to check if a site is open
int is_open(int grid[N][N], int i, int j) {
  return (grid[i][j] == 1);
}

// Function to check if a site is full
int is_full(int grid[N][N], int i, int j) {
  return (grid[i][j] == 2);
}

// Function to check if a site is blocked
int is_blocked(int grid[N][N], int i, int j) {
  return (grid[i][j] == 0);
}

// Function to check if a site is percolated
int is_percolated(int grid[N][N], int i, int j) {
  return (is_open(grid, i, j) && (is_open(grid, i+1, j) || is_open(grid, i-1, j) || is_open(grid, i, j+1) || is_open(grid, i, j-1)));
}

// Function to fill the grid with random values
void fill_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (rand() < RAND_MAX * P) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Function to print the grid
void print_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (is_open(grid, i, j)) {
        printf("  ");
      } else if (is_blocked(grid, i, j)) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

// Function to run the simulation
void run_simulation(int grid[N][N]) {
  int n_percolated = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (is_percolated(grid, i, j)) {
        n_percolated++;
      }
    }
  }
  printf("Percentage of percolated sites: %.2f%%\n", 100.0 * n_percolated / (N * N));
}

// Main function
int main() {
  int grid[N][N];
  fill_grid(grid);
  print_grid(grid);
  run_simulation(grid);
  return 0;
}