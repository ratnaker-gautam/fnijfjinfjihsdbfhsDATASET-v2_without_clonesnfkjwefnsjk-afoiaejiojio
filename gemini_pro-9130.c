//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
/* C Percolation Simulator */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Constants */
#define GRID_SIZE 100
#define PROBABILITY 0.5

/* Grid */
int grid[GRID_SIZE][GRID_SIZE];

/* Function to initialize the grid */
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() < RAND_MAX * PROBABILITY) ? 1 : 0;
    }
  }
}

/* Function to print the grid */
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

/* Function to check if a cell is open */
int is_open(int x, int y) {
  return grid[x][y] == 1;
}

/* Function to check if a cell is part of a cluster */
int is_cluster(int x, int y) {
  return grid[x][y] == 2;
}

/* Function to find the cluster size */
int cluster_size(int x, int y) {
  if (!is_cluster(x, y)) {
    return 0;
  }
  int size = 1;
  grid[x][y] = 3;  // Mark the cell as visited
  if (is_cluster(x - 1, y)) {
    size += cluster_size(x - 1, y);
  }
  if (is_cluster(x + 1, y)) {
    size += cluster_size(x + 1, y);
  }
  if (is_cluster(x, y - 1)) {
    size += cluster_size(x, y - 1);
  }
  if (is_cluster(x, y + 1)) {
    size += cluster_size(x, y + 1);
  }
  return size;
}

/* Function to find the largest cluster */
int largest_cluster() {
  int max_size = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int size = cluster_size(i, j);
      if (size > max_size) {
        max_size = size;
      }
    }
  }
  return max_size;
}

/* Main function */
int main() {
  // Seed the random number generator
  srand((unsigned int)time(NULL));

  // Initialize the grid
  init_grid();

  // Print the initial grid
  print_grid();

  // Find the largest cluster
  int size = largest_cluster();

  // Print the size of the largest cluster
  printf("Size of the largest cluster: %d\n", size);

  return 0;
}