//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 10

// Define the probability of a site being open
#define OPEN_PROBABILITY 0.5

// Define the number of Monte Carlo simulations to run
#define NUM_SIMULATIONS 100

// Define the data structure for a site
typedef struct site {
  int open; // 1 if the site is open, 0 otherwise
  int visited; // 1 if the site has been visited, 0 otherwise
} site;

// Declare the grid
site grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j].open = (rand() < OPEN_PROBABILITY * RAND_MAX);
      grid[i][j].visited = 0;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j].open);
    }
    printf("\n");
  }
}

// Perform a depth-first search to find all connected open sites
int dfs(int i, int j) {
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
    return 0; // Out of bounds
  }

  if (grid[i][j].visited) {
    return 0; // Already visited
  }

  if (!grid[i][j].open) {
    return 0; // Not open
  }

  grid[i][j].visited = 1; // Mark the site as visited

  // Recursively visit all adjacent open sites
  int count = 1;
  count += dfs(i - 1, j);
  count += dfs(i + 1, j);
  count += dfs(i, j - 1);
  count += dfs(i, j + 1);

  return count;
}

// Run a Monte Carlo simulation to estimate the probability of percolation
double run_simulation() {
  // Initialize the grid
  initialize_grid();

  // Perform a depth-first search to find the largest cluster of open sites
  int max_cluster_size = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (!grid[i][j].visited) {
        int cluster_size = dfs(i, j);
        if (cluster_size > max_cluster_size) {
          max_cluster_size = cluster_size;
        }
      }
    }
  }

  // Return the probability of percolation as the ratio of the size of the largest cluster
  // to the total number of sites
  return (double)max_cluster_size / (GRID_SIZE * GRID_SIZE);
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Run the Monte Carlo simulation multiple times and average the results
  double avg_prob_percolation = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    avg_prob_percolation += run_simulation();
  }
  avg_prob_percolation /= NUM_SIMULATIONS;

  // Print the average probability of percolation
  printf("Average probability of percolation: %f\n", avg_prob_percolation);

  return 0;
}