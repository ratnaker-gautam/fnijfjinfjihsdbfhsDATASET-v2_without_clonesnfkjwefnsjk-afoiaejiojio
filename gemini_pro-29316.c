//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Set the grid size
#define GRID_SIZE 30

// Set the number of simulations
#define NUM_SIMULATIONS 1000

// Set the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the cell states
#define OPEN 1
#define CLOSED 0

// Define the directions
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Initialize the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to generate a random number between 0 and 1
double rand01() {
  return (double)rand() / (double)RAND_MAX;
}

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand01() < OPEN_PROBABILITY) {
        grid[i][j] = OPEN;
      } else {
        grid[i][j] = CLOSED;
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
  return grid[i][j] == OPEN;
}

// Function to check if a cell is part of a cluster
int is_cluster(int i, int j) {
  if (!is_open(i, j)) {
    return 0;
  }
  if (grid[i][j] == -1) {
    return 0;
  }
  return 1;
}

// Function to find the cluster size
int find_cluster_size(int i, int j) {
  if (!is_cluster(i, j)) {
    return 0;
  }
  int size = 1;
  grid[i][j] = -1;
  size += find_cluster_size(i + 1, j);
  size += find_cluster_size(i - 1, j);
  size += find_cluster_size(i, j + 1);
  size += find_cluster_size(i, j - 1);
  return size;
}

// Function to find the largest cluster size
int find_largest_cluster_size() {
  int max_size = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (is_cluster(i, j)) {
        int size = find_cluster_size(i, j);
        if (size > max_size) {
          max_size = size;
        }
      }
    }
  }
  return max_size;
}

// Function to run the simulation
void run_simulation() {
  int largest_cluster_size = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    init_grid();
    int size = find_largest_cluster_size();
    if (size > largest_cluster_size) {
      largest_cluster_size = size;
    }
  }
  printf("Largest cluster size: %d\n", largest_cluster_size);
}

int main() {
  srand(time(NULL));
  run_simulation();
  return 0;
}