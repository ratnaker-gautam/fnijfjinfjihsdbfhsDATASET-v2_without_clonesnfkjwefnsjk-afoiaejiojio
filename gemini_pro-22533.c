//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[HEIGHT][WIDTH];

void generate_maze() {
  int i, j;

  // Initialize maze to all walls
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create starting point
  maze[0][0] = 0;

  // Create end point
  maze[HEIGHT - 1][WIDTH - 1] = 0;

  // Generate maze using Prim's algorithm
  int visited[HEIGHT][WIDTH];
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      visited[i][j] = 0;
    }
  }
  visited[0][0] = 1;

  while (1) {
    // Find unvisited neighbor of visited cell
    int unvisited_neighbors[4][2];
    int num_unvisited_neighbors = 0;
    if (!visited[i - 1][j] && !maze[i - 1][j]) {
      unvisited_neighbors[num_unvisited_neighbors][0] = i - 1;
      unvisited_neighbors[num_unvisited_neighbors][1] = j;
      num_unvisited_neighbors++;
    }
    if (!visited[i + 1][j] && !maze[i + 1][j]) {
      unvisited_neighbors[num_unvisited_neighbors][0] = i + 1;
      unvisited_neighbors[num_unvisited_neighbors][1] = j;
      num_unvisited_neighbors++;
    }
    if (!visited[i][j - 1] && !maze[i][j - 1]) {
      unvisited_neighbors[num_unvisited_neighbors][0] = i;
      unvisited_neighbors[num_unvisited_neighbors][1] = j - 1;
      num_unvisited_neighbors++;
    }
    if (!visited[i][j + 1] && !maze[i][j + 1]) {
      unvisited_neighbors[num_unvisited_neighbors][0] = i;
      unvisited_neighbors[num_unvisited_neighbors][1] = j + 1;
      num_unvisited_neighbors++;
    }

    // If no unvisited neighbors, break
    if (num_unvisited_neighbors == 0) {
      break;
    }

    // Choose random unvisited neighbor
    int random_index = rand() % num_unvisited_neighbors;
    int neighbor_i = unvisited_neighbors[random_index][0];
    int neighbor_j = unvisited_neighbors[random_index][1];

    // Remove wall between visited cell and neighbor
    maze[i][j] = 0;
    maze[neighbor_i][neighbor_j] = 0;

    // Mark neighbor as visited
    visited[neighbor_i][neighbor_j] = 1;
  }
}

void print_maze() {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (maze[i][j]) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  generate_maze();
  print_maze();

  return 0;
}