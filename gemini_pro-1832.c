//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to generate a random grid of cells
void generate_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the open probability, then the cell is open
      if (r < OPEN_PROBABILITY) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Function to print the grid of cells
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Print the cell value
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int i, int j) {
  // Check if the cell is within the grid bounds
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }

  // Check if the cell is open
  return grid[i][j] == 1;
}

// Function to check if a cell is part of a cluster
int is_in_cluster(int i, int j, int cluster_id) {
  // Check if the cell is within the grid bounds
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }

  // Check if the cell is part of the cluster
  return grid[i][j] == cluster_id;
}

// Function to find the size of a cluster
int find_cluster_size(int i, int j, int cluster_id) {
  // Initialize the cluster size to 0
  int cluster_size = 0;

  // Check if the cell is within the grid bounds
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }

  // Check if the cell is part of the cluster
  if (grid[i][j] != cluster_id) {
    return 0;
  }

  // Increment the cluster size
  cluster_size++;

  // Recursively find the size of the cluster in all directions
  cluster_size += find_cluster_size(i - 1, j, cluster_id);
  cluster_size += find_cluster_size(i + 1, j, cluster_id);
  cluster_size += find_cluster_size(i, j - 1, cluster_id);
  cluster_size += find_cluster_size(i, j + 1, cluster_id);

  // Return the cluster size
  return cluster_size;
}

// Function to find the largest cluster in the grid
int find_largest_cluster() {
  // Initialize the largest cluster size to 0
  int largest_cluster_size = 0;

  // Initialize the cluster id to 1
  int cluster_id = 1;

  // Iterate over all the cells in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Check if the cell is open
      if (is_open(i, j)) {
        // Check if the cell is part of a cluster
        if (!is_in_cluster(i, j, cluster_id)) {
          // Find the size of the cluster
          int cluster_size = find_cluster_size(i, j, cluster_id);

          // Update the largest cluster size if necessary
          if (cluster_size > largest_cluster_size) {
            largest_cluster_size = cluster_size;
          }

          // Increment the cluster id
          cluster_id++;
        }
      }
    }
  }

  // Return the largest cluster size
  return largest_cluster_size;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random grid of cells
  generate_grid();

  // Print the grid of cells
  printf("Grid of cells:\n");
  print_grid();

  // Find the largest cluster in the grid
  int largest_cluster_size = find_largest_cluster();

  // Print the largest cluster size
  printf("Largest cluster size: %d\n", largest_cluster_size);

  return 0;
}