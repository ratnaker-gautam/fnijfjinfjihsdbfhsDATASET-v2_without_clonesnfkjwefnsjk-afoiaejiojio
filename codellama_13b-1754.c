//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: scientific
// Percolation Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Global variables
const int N = 100; // grid size
const int M = 1000; // number of trials

// Functions
void initialize_grid(int grid[N][N]);
int is_percolated(int grid[N][N]);
void open_site(int grid[N][N], int row, int col);
void close_site(int grid[N][N], int row, int col);
void print_grid(int grid[N][N]);

// Main function
int main() {
  int grid[N][N];
  initialize_grid(grid);

  for (int i = 0; i < M; i++) {
    int row = rand() % N;
    int col = rand() % N;
    open_site(grid, row, col);

    if (is_percolated(grid)) {
      print_grid(grid);
      break;
    }
  }

  return 0;
}

// Functions

void initialize_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }
}

int is_percolated(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    if (grid[i][0] == 1 && grid[i][N - 1] == 1) {
      return 1;
    }
  }
  return 0;
}

void open_site(int grid[N][N], int row, int col) {
  grid[row][col] = 1;

  if (row > 0 && grid[row - 1][col] == 0) {
    open_site(grid, row - 1, col);
  }
  if (row < N - 1 && grid[row + 1][col] == 0) {
    open_site(grid, row + 1, col);
  }
  if (col > 0 && grid[row][col - 1] == 0) {
    open_site(grid, row, col - 1);
  }
  if (col < N - 1 && grid[row][col + 1] == 0) {
    open_site(grid, row, col + 1);
  }
}

void close_site(int grid[N][N], int row, int col) {
  grid[row][col] = 0;

  if (row > 0 && grid[row - 1][col] == 0) {
    close_site(grid, row - 1, col);
  }
  if (row < N - 1 && grid[row + 1][col] == 0) {
    close_site(grid, row + 1, col);
  }
  if (col > 0 && grid[row][col - 1] == 0) {
    close_site(grid, row, col - 1);
  }
  if (col < N - 1 && grid[row][col + 1] == 0) {
    close_site(grid, row, col + 1);
  }
}

void print_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}