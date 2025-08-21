//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 10

int main() {
  int maze[SIZE][SIZE];
  int visited[SIZE][SIZE];
  int x, y;

  // Initialize the maze
  for (x = 0; x < SIZE; x++) {
    for (y = 0; y < SIZE; y++) {
      maze[x][y] = 1;
      visited[x][y] = 0;
    }
  }

  // Generate the maze
  x = 0;
  y = 0;
  visited[x][y] = 1;
  while (true) {
    // Check if there are any unvisited neighbors
    bool unvisited = false;
    if (x > 0 && visited[x - 1][y] == 0) {
      unvisited = true;
    }
    if (x < SIZE - 1 && visited[x + 1][y] == 0) {
      unvisited = true;
    }
    if (y > 0 && visited[x][y - 1] == 0) {
      unvisited = true;
    }
    if (y < SIZE - 1 && visited[x][y + 1] == 0) {
      unvisited = true;
    }

    // If there are no unvisited neighbors, backtrack
    if (!unvisited) {
      while (true) {
        // Backtrack until we find a visited neighbor
        if (x > 0 && visited[x - 1][y]) {
          x--;
          break;
        }
        if (x < SIZE - 1 && visited[x + 1][y]) {
          x++;
          break;
        }
        if (y > 0 && visited[x][y - 1]) {
          y--;
          break;
        }
        if (y < SIZE - 1 && visited[x][y + 1]) {
          y++;
          break;
        }

        // If we can't backtrack any further, we're done
        if (x == 0 && y == 0) {
          return 0;
        }
      }
    } else {
      // Choose a random unvisited neighbor
      int neighbors[4];
      int num_neighbors = 0;
      if (x > 0 && visited[x - 1][y] == 0) {
        neighbors[num_neighbors] = x - 1;
        num_neighbors++;
      }
      if (x < SIZE - 1 && visited[x + 1][y] == 0) {
        neighbors[num_neighbors] = x + 1;
        num_neighbors++;
      }
      if (y > 0 && visited[x][y - 1] == 0) {
        neighbors[num_neighbors] = y - 1;
        num_neighbors++;
      }
      if (y < SIZE - 1 && visited[x][y + 1] == 0) {
        neighbors[num_neighbors] = y + 1;
        num_neighbors++;
      }
      int next = rand() % num_neighbors;
      x = neighbors[next];
      y = neighbors[next];
      visited[x][y] = 1;
    }
  }

  // Print the maze
  for (x = 0; x < SIZE; x++) {
    for (y = 0; y < SIZE; y++) {
      if (maze[x][y] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  return 0;
}