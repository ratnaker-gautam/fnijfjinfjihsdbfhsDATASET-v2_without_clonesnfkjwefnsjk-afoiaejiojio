//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10

char grid[NUM_ROWS][NUM_COLS];
int visited[NUM_ROWS][NUM_COLS];
int num_open_sites;
int num_percolated_sites;

void print_grid() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%c ", grid[i][j]);
    }
    printf("\n");
  }
}

int is_valid_site(int row, int col) {
  return row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS;
}

int is_open_site(int row, int col) {
  return grid[row][col] == '.';
}

int is_visited_site(int row, int col) {
  return visited[row][col];
}

void mark_visited(int row, int col) {
  visited[row][col] = 1;
}

void open_site(int row, int col) {
  if (!is_valid_site(row, col)) {
    return;
  }
  if (is_open_site(row, col)) {
    return;
  }
  grid[row][col] = '.';
  num_open_sites++;
}

void close_site(int row, int col) {
  if (!is_valid_site(row, col)) {
    return;
  }
  if (!is_open_site(row, col)) {
    return;
  }
  grid[row][col] = '#';
  num_open_sites--;
}

int is_percolated_site(int row, int col) {
  return is_open_site(row, col) && (row == 0 || is_percolated_site(row - 1, col));
}

void mark_percolated(int row, int col) {
  if (!is_valid_site(row, col)) {
    return;
  }
  if (!is_percolated_site(row, col)) {
    return;
  }
  visited[row][col] = 1;
  num_percolated_sites++;
}

void percolate_site(int row, int col) {
  if (!is_valid_site(row, col)) {
    return;
  }
  if (!is_open_site(row, col)) {
    return;
  }
  if (is_percolated_site(row, col)) {
    return;
  }
  mark_percolated(row, col);
  percolate_site(row - 1, col);
  percolate_site(row + 1, col);
  percolate_site(row, col - 1);
  percolate_site(row, col + 1);
}

int main() {
  srand(time(NULL));

  // Initialize the grid
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      grid[i][j] = '#';
      visited[i][j] = 0;
    }
  }

  // Open some sites
  for (int i = 0; i < NUM_ROWS * NUM_COLS / 2; i++) {
    int row = rand() % NUM_ROWS;
    int col = rand() % NUM_COLS;
    open_site(row, col);
  }

  // Percolate the sites
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      percolate_site(i, j);
    }
  }

  // Print the grid
  print_grid();

  // Print the number of open sites
  printf("Number of open sites: %d\n", num_open_sites);

  // Print the number of percolated sites
  printf("Number of percolated sites: %d\n", num_percolated_sites);

  return 0;
}