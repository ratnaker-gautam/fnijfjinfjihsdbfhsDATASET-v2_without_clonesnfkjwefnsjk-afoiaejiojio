//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the cell types
#define CELL_EMPTY 0
#define CELL_WALL 1

// Define the directions
#define DIR_NORTH 0
#define DIR_EAST 1
#define DIR_SOUTH 2
#define DIR_WEST 3

// Create a new maze
int maze[MAZE_WIDTH][MAZE_HEIGHT];

// Initialize the maze
void init_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = CELL_WALL;
    }
  }
}

// Generate a random maze
void generate_maze() {
  // Set the starting cell
  int x = 0;
  int y = 0;

  // Create a stack to store the visited cells
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int top = 0;

  // While there are still unvisited cells
  while (top != 0) {
    // Push the current cell onto the stack
    stack[top++] = x + y * MAZE_WIDTH;

    // Mark the current cell as visited
    maze[x][y] = CELL_EMPTY;

    // Get a list of unvisited neighbors of the current cell
    int neighbors[4];
    int num_neighbors = 0;
    if (x > 0 && maze[x - 1][y] == CELL_WALL) {
      neighbors[num_neighbors++] = DIR_NORTH;
    }
    if (y > 0 && maze[x][y - 1] == CELL_WALL) {
      neighbors[num_neighbors++] = DIR_EAST;
    }
    if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == CELL_WALL) {
      neighbors[num_neighbors++] = DIR_SOUTH;
    }
    if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == CELL_WALL) {
      neighbors[num_neighbors++] = DIR_WEST;
    }

    // If there are no unvisited neighbors, pop the current cell from the stack
    if (num_neighbors == 0) {
      top--;
      x = stack[top] % MAZE_WIDTH;
      y = stack[top] / MAZE_WIDTH;
    } else {
      // Choose a random unvisited neighbor
      int direction = neighbors[rand() % num_neighbors];

      // Move to the chosen neighbor
      switch (direction) {
      case DIR_NORTH:
        x--;
        break;
      case DIR_EAST:
        y--;
        break;
      case DIR_SOUTH:
        x++;
        break;
      case DIR_WEST:
        y++;
        break;
      }

      // Break the wall between the current cell and the chosen neighbor
      maze[x][y] = CELL_EMPTY;
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j] == CELL_WALL) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the maze
  init_maze();

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}