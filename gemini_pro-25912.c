//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
// This program simulates the percolation of water through a grid of cells.
// The grid is represented by a 2D array of integers, where each cell can
// be either open or closed. Open cells allow water to flow through them,
// while closed cells do not.
//
// The program starts by creating a grid of cells and then randomly opening
// a certain percentage of the cells. It then simulates the percolation of
// water through the grid by repeatedly dropping water droplets onto the top
// of the grid and allowing them to flow down through the open cells.
//
// The program tracks the number of clusters of open cells that are connected
// to the top of the grid. This number is a measure of the "percolation
// threshold" of the grid, which is the percentage of open cells that must
// be present in order for water to be able to flow from the top of the grid
// to the bottom.
//
// The program continues to simulate the percolation of water until either
// all of the water droplets have been dropped or until the percolation
// threshold has been reached.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The size of the grid.
#define N 100

// The percentage of cells that are open.
#define P 0.5

// The number of water droplets to drop.
#define M 1000

// The grid of cells.
int grid[N][N];

// The number of clusters of open cells that are connected to the top of the grid.
int clusters;

// The main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create the grid of cells.
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < P * RAND_MAX) ? 1 : 0;
    }
  }

  // Simulate the percolation of water through the grid.
  for (int i = 0; i < M; i++) {
    // Drop a water droplet onto the top of the grid.
    int x = rand() % N;
    int y = 0;

    // Find the first open cell below the water droplet.
    while (y < N && grid[y][x] == 0) {
      y++;
    }

    // If the water droplet has reached the bottom of the grid, then increment the number of clusters.
    if (y == N) {
      clusters++;
    }

    // Otherwise, mark the cell as open and add it to the current cluster.
    else {
      grid[y][x] = 1;
      clusters++;
    }
  }

  // Print the number of clusters.
  printf("The number of clusters is: %d\n", clusters);

  return 0;
}