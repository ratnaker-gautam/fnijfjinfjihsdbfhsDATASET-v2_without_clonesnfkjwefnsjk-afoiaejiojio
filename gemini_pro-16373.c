//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 100
#define HEIGHT 100

// Probability of a cell being open
#define P 0.5

// Types of cells
#define OPEN 1
#define CLOSED 0

// Function to generate a random grid
void generate_grid(int grid[][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? OPEN : CLOSED;
    }
  }
}

// Function to print the grid
void print_grid(int grid[][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int grid[][WIDTH], int x, int y) {
  return grid[x][y] == OPEN;
}

// Function to check if a cell is closed
int is_closed(int grid[][WIDTH], int x, int y) {
  return grid[x][y] == CLOSED;
}

// Function to check if a cell is on the top edge
int is_top_edge(int x) {
  return x == 0;
}

// Function to check if a cell is on the bottom edge
int is_bottom_edge(int x) {
  return x == HEIGHT - 1;
}

// Function to check if a cell is on the left edge
int is_left_edge(int y) {
  return y == 0;
}

// Function to check if a cell is on the right edge
int is_right_edge(int y) {
  return y == WIDTH - 1;
}

// Function to check if a cell is in the center
int is_center(int x, int y) {
  return x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1;
}

// Function to check if a cell has an open neighbor
int has_open_neighbor(int grid[][WIDTH], int x, int y) {
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (is_open(grid, x + i, y + j) && !(i == 0 && j == 0)) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to simulate percolation
int simulate_percolation(int grid[][WIDTH]) {
  // Initialize the queue of cells to be checked
  int queue[HEIGHT * WIDTH][2];
  int head = 0;
  int tail = 0;

  // Add the top edge cells to the queue
  for (int y = 0; y < WIDTH; y++) {
    if (is_open(grid, 0, y)) {
      queue[tail][0] = 0;
      queue[tail][1] = y;
      tail++;
    }
  }

  // While the queue is not empty
  while (head != tail) {
    // Get the next cell from the queue
    int x = queue[head][0];
    int y = queue[head][1];
    head++;

    // Check if the cell is on the bottom edge
    if (is_bottom_edge(x)) {
      return 1;
    }

    // Check if the cell has an open neighbor
    if (has_open_neighbor(grid, x, y)) {
      // Add the open neighbors to the queue
      for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
          if (is_open(grid, x + i, y + j) && !(i == 0 && j == 0)) {
            queue[tail][0] = x + i;
            queue[tail][1] = y + j;
            tail++;
          }
        }
      }
    }
  }

  // If the queue is empty, then there is no path from the top to the bottom of the grid
  return 0;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the grid
  int grid[HEIGHT][WIDTH];
  generate_grid(grid);

  // Print the grid
  printf("Initial grid:\n");
  print_grid(grid);

  // Simulate percolation
  int result = simulate_percolation(grid);

  // Print the result
  printf("Percolation result: %d\n", result);

  return 0;
}