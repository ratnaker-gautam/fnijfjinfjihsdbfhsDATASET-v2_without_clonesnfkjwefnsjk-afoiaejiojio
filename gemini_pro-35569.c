//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: grateful
// A grateful traveler's guide to finding the shortest path through a maze of gratitude.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the maze with a random distribution of obstacles.
int maze[100][100];
int visited[100][100];
int path[100][100];

// Generate a random maze.
void generate_maze() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      maze[i][j] = rand() % 2;
    }
  }
}

// Solve the maze using a greedy algorithm.
void solve_maze() {
  // Start at the top-left corner of the maze.
  int x = 0;
  int y = 0;

  // While we have not reached the bottom-right corner of the maze.
  while (x != 99 || y != 99) {
    // Check if we can move right.
    if (x + 1 < 100 && !visited[x + 1][y] && maze[x + 1][y] != 1) {
      x++;
    }
    // Otherwise, check if we can move down.
    else if (y + 1 < 100 && !visited[x][y + 1] && maze[x][y + 1] != 1) {
      y++;
    }
    // Otherwise, check if we can move left.
    else if (x - 1 >= 0 && !visited[x - 1][y] && maze[x - 1][y] != 1) {
      x--;
    }
    // Otherwise, we must move up.
    else {
      y--;
    }

    // Mark the current cell as visited.
    visited[x][y] = 1;

    // Store the current cell in the path.
    path[x][y] = 1;
  }
}

// Print the path.
void print_path() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      printf("%d ", path[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate the maze.
  generate_maze();

  // Solve the maze.
  solve_maze();

  // Print the path.
  print_path();

  return 0;
}