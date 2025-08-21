//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#define WIDTH 30
#define HEIGHT 20

// The maze will be represented by a 2D array. Each cell in the
// array will be either a wall ('#') or a path (' ').
char maze[HEIGHT][WIDTH];

// The following arrays define the possible directions that a cell
// can be connected to.
int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};

// This function generates a random maze using the Prim's algorithm.
void generate_maze() {
  // Initialize the maze to all walls.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a set of all unvisited cells.
  int num_unvisited = HEIGHT * WIDTH;
  int unvisited[num_unvisited];
  for (int i = 0; i < num_unvisited; i++) {
    unvisited[i] = i;
  }

  // Select a random starting cell.
  int current_cell = rand() % num_unvisited;

  // While there are still unvisited cells,
  while (num_unvisited > 0) {
    // Get the current cell's coordinates.
    int x = current_cell % WIDTH;
    int y = current_cell / WIDTH;

    // Mark the current cell as visited.
    maze[y][x] = ' ';
    num_unvisited--;

    // Get a list of all the current cell's neighbors.
    int neighbors[4];
    int num_neighbors = 0;
    for (int i = 0; i < 4; i++) {
      int nx = x + dc[i];
      int ny = y + dr[i];
      if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == '#') {
        neighbors[num_neighbors++] = ny * WIDTH + nx;
      }
    }

    // If the current cell has any unvisited neighbors,
    if (num_neighbors > 0) {
      // Select a random neighbor.
      int next_cell = rand() % num_neighbors;
      int nx = neighbors[next_cell] % WIDTH;
      int ny = neighbors[next_cell] / WIDTH;

      // Remove the wall between the current cell and the neighbor.
      maze[(y + ny) / 2][(x + nx) / 2] = ' ';

      // Add the neighbor to the set of unvisited cells.
      unvisited[num_unvisited++] = neighbors[next_cell];

      // Make the neighbor the current cell.
      current_cell = neighbors[next_cell];
    }
  }
}

// This function prints the maze to the console.
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// This is the main function.
int main() {
  // Generate a maze.
  generate_maze();

  // Print the maze.
  print_maze();

  return 0;
}