//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_WIDTH 25
#define MAZE_HEIGHT 25

// Define the possible directions of movement
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the possible cell states
#define EMPTY 0
#define WALL 1
#define VISITED 2

// Create a 2D array to represent the maze
int maze[MAZE_WIDTH][MAZE_HEIGHT];

// Create a stack to store the path taken through the maze
int stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

// Function to initialize the maze
void init_maze() {
  // Set all cells to EMPTY
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = EMPTY;
    }
  }

  // Set the outer walls to WALL
  for (int i = 0; i < MAZE_WIDTH; i++) {
    maze[i][0] = WALL;
    maze[i][MAZE_HEIGHT - 1] = WALL;
  }
  for (int j = 0; j < MAZE_HEIGHT; j++) {
    maze[0][j] = WALL;
    maze[MAZE_WIDTH - 1][j] = WALL;
  }
}

// Function to generate a maze using depth-first search
void generate_maze() {
  // Start at a random cell
  int x = rand() % MAZE_WIDTH;
  int y = rand() % MAZE_HEIGHT;

  // Mark the cell as visited
  maze[x][y] = VISITED;

  // Push the cell onto the stack
  stack[stack_top++] = x;
  stack[stack_top++] = y;

  // While there are still cells on the stack
  while (stack_top > 0) {
    // Pop the top cell from the stack
    x = stack[--stack_top];
    y = stack[--stack_top];

    // Get a list of the unvisited neighbors of the cell
    int neighbors[4];
    int num_neighbors = 0;
    if (maze[x + 1][y] == EMPTY) {
      neighbors[num_neighbors++] = EAST;
    }
    if (maze[x - 1][y] == EMPTY) {
      neighbors[num_neighbors++] = WEST;
    }
    if (maze[x][y + 1] == EMPTY) {
      neighbors[num_neighbors++] = SOUTH;
    }
    if (maze[x][y - 1] == EMPTY) {
      neighbors[num_neighbors++] = NORTH;
    }

    // If there are any unvisited neighbors
    if (num_neighbors > 0) {
      // Choose a random neighbor
      int neighbor = neighbors[rand() % num_neighbors];

      // Mark the neighbor as visited
      switch (neighbor) {
        case EAST:
          maze[x + 1][y] = VISITED;
          break;
        case WEST:
          maze[x - 1][y] = VISITED;
          break;
        case SOUTH:
          maze[x][y + 1] = VISITED;
          break;
        case NORTH:
          maze[x][y - 1] = VISITED;
          break;
      }

      // Push the neighbor onto the stack
      stack[stack_top++] = x + (neighbor == EAST) - (neighbor == WEST);
      stack[stack_top++] = y + (neighbor == SOUTH) - (neighbor == NORTH);
    }
  }
}

// Function to print the maze to the console
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      switch (maze[i][j]) {
        case EMPTY:
          printf(" ");
          break;
        case WALL:
          printf("#");
          break;
        case VISITED:
          printf(".");
          break;
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Initialize the maze
  init_maze();

  // Generate the maze
  generate_maze();

  // Print the maze to the console
  print_maze();

  return 0;
}