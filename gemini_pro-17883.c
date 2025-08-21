//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 100

// Probability of a site being open
#define P 0.5

// Function to generate a random grid
void generate_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
    }
  }
}

// Function to print the grid
void print_grid(int grid[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the grid percolates
int percolates(int grid[N][N]) {
  // Create a visited array
  int visited[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      visited[i][j] = 0;
    }
  }

  // Start from the top row
  for (int i = 0; i < N; i++) {
    if (grid[i][0] == 1) {
      // Perform a depth-first search to find all connected sites
      int stack[N * N];
      int top = 0;
      stack[top++] = i * N + 0;  // Push the starting site onto the stack
      while (top > 0) {
        // Pop the top site from the stack
        int site = stack[--top];
        int x = site / N;
        int y = site % N;

        // Mark the site as visited
        visited[x][y] = 1;

        // Check if the site has reached the bottom row
        if (x == N - 1) {
          return 1;  // The grid percolates
        }

        // Push all adjacent sites onto the stack
        if (x > 0 && grid[x - 1][y] == 1 && visited[x - 1][y] == 0) {
          stack[top++] = (x - 1) * N + y;
        }
        if (y > 0 && grid[x][y - 1] == 1 && visited[x][y - 1] == 0) {
          stack[top++] = x * N + (y - 1);
        }
        if (x < N - 1 && grid[x + 1][y] == 1 && visited[x + 1][y] == 0) {
          stack[top++] = (x + 1) * N + y;
        }
        if (y < N - 1 && grid[x][y + 1] == 1 && visited[x][y + 1] == 0) {
          stack[top++] = x * N + (y + 1);
        }
      }
    }
  }

  // The grid does not percolate
  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a grid
  int grid[N][N];
  generate_grid(grid);

  // Print the grid
  printf("Grid:\n");
  print_grid(grid);

  // Check if the grid percolates
  int result = percolates(grid);
  if (result) {
    printf("The grid percolates.\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}