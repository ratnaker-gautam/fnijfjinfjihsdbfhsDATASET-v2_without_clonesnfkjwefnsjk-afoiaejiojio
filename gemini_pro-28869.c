//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // size of the grid

// create a grid of size N x N
int grid[N][N];

// initialize the grid to 0
void init_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = 0;
    }
  }
}

// open a site at (i, j)
void open_site(int i, int j) {
  grid[i][j] = 1;
}

// check if a site at (i, j) is open
int is_open(int i, int j) {
  return grid[i][j] == 1;
}

// check if a site at (i, j) is percolated
int is_percolated(int i, int j) {
  // check if the site is open
  if (!is_open(i, j)) {
    return 0;
  }

  // check if the site is connected to the top of the grid
  if (i == 0) {
    return 1;
  }

  // check if the site is connected to the bottom of the grid
  if (i == N - 1) {
    return 1;
  }

  // check if the site is connected to the left of the grid
  if (j == 0) {
    return is_percolated(i, j + 1);
  }

  // check if the site is connected to the right of the grid
  if (j == N - 1) {
    return is_percolated(i, j - 1);
  }

  // check if the site is connected to the top left of the grid
  if (is_percolated(i - 1, j - 1)) {
    return 1;
  }

  // check if the site is connected to the top right of the grid
  if (is_percolated(i - 1, j + 1)) {
    return 1;
  }

  // check if the site is connected to the bottom left of the grid
  if (is_percolated(i + 1, j - 1)) {
    return 1;
  }

  // check if the site is connected to the bottom right of the grid
  if (is_percolated(i + 1, j + 1)) {
    return 1;
  }

  // the site is not percolated
  return 0;
}

// print the grid
void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // initialize the grid
  init_grid();

  // open a site at (i, j)
  int i, j;
  printf("Enter the row and column of the site to open: ");
  scanf("%d %d", &i, &j);
  open_site(i, j);

  // print the grid
  print_grid();

  // check if the site is percolated
  if (is_percolated(i, j)) {
    printf("The site is percolated.\n");
  } else {
    printf("The site is not percolated.\n");
  }

  return 0;
}