//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

int maze[MAZE_WIDTH][MAZE_HEIGHT];

void generate_maze() {
  // Initialize the maze with walls
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = 1;
    }
  }

  // Create a stack to keep track of visited cells
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int stack_top = 0;

  // Start at a random cell
  int x = rand() % MAZE_WIDTH;
  int y = rand() % MAZE_HEIGHT;

  // Push the starting cell onto the stack
  stack[stack_top++] = x + y * MAZE_WIDTH;

  // While the stack is not empty
  while (stack_top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--stack_top];

    // Get the x and y coordinates of the cell
    x = cell % MAZE_WIDTH;
    y = cell / MAZE_WIDTH;

    // Mark the cell as visited
    maze[x][y] = 0;

    // Get a list of unvisited neighbors of the cell
    int neighbors[4];
    int num_neighbors = 0;
    if (x > 0 && maze[x - 1][y] == 1) {
      neighbors[num_neighbors++] = (x - 1) + y * MAZE_WIDTH;
    }
    if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == 1) {
      neighbors[num_neighbors++] = (x + 1) + y * MAZE_WIDTH;
    }
    if (y > 0 && maze[x][y - 1] == 1) {
      neighbors[num_neighbors++] = x + (y - 1) * MAZE_WIDTH;
    }
    if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == 1) {
      neighbors[num_neighbors++] = x + (y + 1) * MAZE_WIDTH;
    }

    // If there are any unvisited neighbors
    if (num_neighbors > 0) {
      // Choose a random neighbor
      int neighbor = neighbors[rand() % num_neighbors];

      // Push the neighbor onto the stack
      stack[stack_top++] = neighbor;

      // Remove the wall between the cell and the neighbor
      if (neighbor == (x - 1) + y * MAZE_WIDTH) {
        maze[x - 1][y] = 0;
      } else if (neighbor == (x + 1) + y * MAZE_WIDTH) {
        maze[x + 1][y] = 0;
      } else if (neighbor == x + (y - 1) * MAZE_WIDTH) {
        maze[x][y - 1] = 0;
      } else if (neighbor == x + (y + 1) * MAZE_WIDTH) {
        maze[x][y + 1] = 0;
      }
    }
  }
}

void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}