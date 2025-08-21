//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10
#define P 0.5

// Grid of open (true) and closed (false) cells
bool grid[N][N];

// Initialize grid with random open/closed cells
void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() / (RAND_MAX + 1.0)) < P;
    }
  }
}

// Check if a cell is open
bool is_open(int i, int j) {
  return grid[i][j];
}

// Check if a cell is on the top edge
bool is_top_edge(int i) {
  return i == 0;
}

// Check if a cell is on the bottom edge
bool is_bottom_edge(int i) {
  return i == N - 1;
}

// Check if a cell is on the left edge
bool is_left_edge(int j) {
  return j == 0;
}

// Check if a cell is on the right edge
bool is_right_edge(int j) {
  return j == N - 1;
}

// Check if a cell is on an edge
bool is_edge(int i, int j) {
  return is_top_edge(i) || is_bottom_edge(i) || is_left_edge(j) || is_right_edge(j);
}

// Check if a cell is accessible from the top
bool is_accessible_from_top(int i, int j) {
  if (is_top_edge(i)) {
    return true;
  } else {
    return grid[i - 1][j];
  }
}

// Check if a cell is accessible from the bottom
bool is_accessible_from_bottom(int i, int j) {
  if (is_bottom_edge(i)) {
    return true;
  } else {
    return grid[i + 1][j];
  }
}

// Check if a cell is accessible from the left
bool is_accessible_from_left(int i, int j) {
  if (is_left_edge(j)) {
    return true;
  } else {
    return grid[i][j - 1];
  }
}

// Check if a cell is accessible from the right
bool is_accessible_from_right(int i, int j) {
  if (is_right_edge(j)) {
    return true;
  } else {
    return grid[i][j + 1];
  }
}

// Check if a cell is accessible from any edge
bool is_accessible_from_edge(int i, int j) {
  return is_accessible_from_top(i, j) || is_accessible_from_bottom(i, j) || is_accessible_from_left(i, j) || is_accessible_from_right(i, j);
}

// Perform a depth-first search to find all cells that are accessible from a given cell
void dfs(int i, int j) {
  grid[i][j] = true;  // Mark cell as visited

  // Recursively visit all adjacent cells
  if (is_accessible_from_top(i, j)) {
    dfs(i - 1, j);
  }
  if (is_accessible_from_bottom(i, j)) {
    dfs(i + 1, j);
  }
  if (is_accessible_from_left(i, j)) {
    dfs(i, j - 1);
  }
  if (is_accessible_from_right(i, j)) {
    dfs(i, j + 1);
  }
}

// Count the number of cells that are accessible from the top edge
int count_accessible_from_top() {
  int count = 0;

  for (int j = 0; j < N; j++) {
    if (is_accessible_from_top(0, j)) {
      count++;
    }
  }

  return count;
}

// Main function
int main() {
  // Initialize grid
  init_grid();

  // Perform depth-first search from each cell on the top edge
  for (int j = 0; j < N; j++) {
    if (is_open(0, j) && !is_accessible_from_edge(0, j)) {
      dfs(0, j);
    }
  }

  // Count the number of cells that are accessible from the top edge
  int count = count_accessible_from_top();

  // Print the count
  printf("Number of cells accessible from the top edge: %d\n", count);

  return 0;
}