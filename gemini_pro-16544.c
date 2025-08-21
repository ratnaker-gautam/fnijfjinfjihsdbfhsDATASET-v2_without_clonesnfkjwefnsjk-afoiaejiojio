//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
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

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }
  return grid[i][j];
}

// Function to check if a cell is part of a cluster
int is_in_cluster(int i, int j, int cluster_num) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0;
  }
  return grid[i][j] == cluster_num;
}

// Function to find the largest cluster
int find_largest_cluster() {
  int max_cluster_size = 0;
  int max_cluster_num = 0;

  // Loop through all the cells in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // If the cell is open, then check if it is part of a cluster
      if (is_open(i, j)) {
        int cluster_num = grid[i][j];

        // If the cell is not part of a cluster, then create a new cluster
        if (cluster_num == 0) {
          cluster_num = ++max_cluster_num;
          grid[i][j] = cluster_num;
        }

        // Check the size of the cluster
        int cluster_size = 0;
        for (int k = 0; k < GRID_SIZE; k++) {
          for (int l = 0; l < GRID_SIZE; l++) {
            if (is_in_cluster(k, l, cluster_num)) {
              cluster_size++;
            }
          }
        }

        // If the cluster size is greater than the maximum cluster size, then update the maximum cluster size
        if (cluster_size > max_cluster_size) {
          max_cluster_size = cluster_size;
        }
      }
    }
  }

  return max_cluster_size;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Run the simulations
  int max_cluster_sizes[NUM_SIMULATIONS];
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    // Find the largest cluster in the grid
    max_cluster_sizes[i] = find_largest_cluster();
  }

  // Calculate the average cluster size
  double avg_cluster_size = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    avg_cluster_size += max_cluster_sizes[i];
  }
  avg_cluster_size /= NUM_SIMULATIONS;

  // Print the average cluster size
  printf("Average cluster size: %f\n", avg_cluster_size);

  return 0;
}