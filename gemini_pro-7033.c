//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// The size of the grid.
#define N 100

// The probability that a cell is open.
#define P 0.5

// The number of simulations to run.
#define NUM_SIMULATIONS 1000

// The grid.
char grid[N][N];

// Function to initialize the grid.
void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? '.' : '#';
    }
  }
}

// Function to print the grid.
void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open.
bool is_open(int i, int j) {
  return grid[i][j] == '.';
}

// Function to check if a cell is closed.
bool is_closed(int i, int j) {
  return grid[i][j] == '#';
}

// Function to check if a cell is on the top of the grid.
bool is_top(int i) {
  return i == 0;
}

// Function to check if a cell is on the bottom of the grid.
bool is_bottom(int i) {
  return i == N - 1;
}

// Function to check if a cell is on the left of the grid.
bool is_left(int j) {
  return j == 0;
}

// Function to check if a cell is on the right of the grid.
bool is_right(int j) {
  return j == N - 1;
}

// Function to check if a cell is on the edge of the grid.
bool is_edge(int i, int j) {
  return is_top(i) || is_bottom(i) || is_left(j) || is_right(j);
}

// Function to check if a cell is in the middle of the grid.
bool is_middle(int i, int j) {
  return !is_edge(i, j);
}

// Function to check if a cell is adjacent to an open cell.
bool is_adjacent_to_open(int i, int j) {
  for (int k = -1; k <= 1; k++) {
    for (int l = -1; l <= 1; l++) {
      if (i + k >= 0 && i + k < N && j + l >= 0 && j + l < N && is_open(i + k, j + l)) {
        return true;
      }
    }
  }
  return false;
}

// Function to check if a cell is part of a cluster.
bool is_in_cluster(int i, int j) {
  if (is_closed(i, j)) {
    return false;
  }
  if (is_edge(i, j)) {
    return true;
  }
  if (is_adjacent_to_open(i, j)) {
    return true;
  }
  return false;
}

// Function to find the size of the largest cluster.
int find_max_cluster_size() {
  int max_cluster_size = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (is_in_cluster(i, j)) {
        int cluster_size = 1;
        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (i + k >= 0 && i + k < N && j + l >= 0 && j + l < N && is_in_cluster(i + k, j + l)) {
              cluster_size++;
            }
          }
        }
        if (cluster_size > max_cluster_size) {
          max_cluster_size = cluster_size;
        }
      }
    }
  }
  return max_cluster_size;
}

// Function to run a simulation.
void run_simulation() {
  init_grid();
  int max_cluster_size = find_max_cluster_size();
  printf("The size of the largest cluster is %d.\n", max_cluster_size);
}

// Function to run multiple simulations.
void run_multiple_simulations() {
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    run_simulation();
  }
}

int main() {
  srand(time(NULL));
  run_multiple_simulations();
  return 0;
}