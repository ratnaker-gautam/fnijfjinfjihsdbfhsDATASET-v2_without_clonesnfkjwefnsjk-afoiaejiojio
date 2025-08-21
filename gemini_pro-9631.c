//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 100

// Define the grid
int grid[N][N];

// Define the probability of a cell being open
double p = 0.5;

// Initialize the grid
void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * p) ? 1 : 0;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a cell is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// Check if a cell is closed
int is_closed(int i, int j) {
  return grid[i][j] == 0;
}

// Check if a cell is on the edge of the grid
int is_edge(int i, int j) {
  return i == 0 || i == N - 1 || j == 0 || j == N - 1;
}

// Check if a cell is in the middle of the grid
int is_middle(int i, int j) {
  return i > 0 && i < N - 1 && j > 0 && j < N - 1;
}

// Check if a cell is part of a cluster
int is_cluster(int i, int j) {
  return grid[i][j] == 2;
}

// Find the cluster that a cell belongs to
int find_cluster(int i, int j) {
  if (is_open(i, j)) {
    return grid[i][j];
  } else {
    return 0;
  }
}

// Merge two clusters
void merge_clusters(int cluster1, int cluster2) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == cluster1) {
        grid[i][j] = cluster2;
      }
    }
  }
}

// Percolate the grid
void percolate() {
  // Initialize the cluster labels
  int cluster_label = 1;

  // Loop over the cells in the grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      // If the cell is open and not part of a cluster
      if (is_open(i, j) && !is_cluster(i, j)) {
        // Find the neighboring cells that are open and part of a cluster
        int neighbors[4];
        neighbors[0] = find_cluster(i - 1, j);
        neighbors[1] = find_cluster(i + 1, j);
        neighbors[2] = find_cluster(i, j - 1);
        neighbors[3] = find_cluster(i, j + 1);

        // If there are no neighboring cells that are part of a cluster
        if (neighbors[0] == 0 && neighbors[1] == 0 && neighbors[2] == 0 && neighbors[3] == 0) {
          // Assign the cell to a new cluster
          grid[i][j] = cluster_label;
          cluster_label++;
        } else {
          // Merge the cell with the neighboring cluster that has the lowest label
          int min_label = neighbors[0];
          for (int k = 1; k < 4; k++) {
            if (neighbors[k] != 0 && neighbors[k] < min_label) {
              min_label = neighbors[k];
            }
          }
          grid[i][j] = min_label;
          for (int k = 1; k < 4; k++) {
            if (neighbors[k] != 0 && neighbors[k] != min_label) {
              merge_clusters(neighbors[k], min_label);
            }
          }
        }
      }
    }
  }
}

// Check if the grid percolates
int does_percolate() {
  // Check if there is a path of open cells from the top to the bottom of the grid
  for (int i = 0; i < N; i++) {
    if (is_open(i, 0)) {
      int cluster = find_cluster(i, 0);
      for (int j = 0; j < N; j++) {
        if (is_open(i, j) && find_cluster(i, j) == cluster) {
          return 1;
        }
      }
    }
  }

  // Otherwise, the grid does not percolate
  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the grid
  print_grid();

  // Percolate the grid
  percolate();

  // Print the grid
  print_grid();

  // Check if the grid percolates
  if (does_percolate()) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}