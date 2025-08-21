//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_SIZE 10

// Define the different types of cells in the maze
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_VISITED 2

// Define the different directions that the maze can be generated in
#define DIR_NORTH 0
#define DIR_EAST 1
#define DIR_SOUTH 2
#define DIR_WEST 3

// Create a 2D array to represent the maze
int maze[MAZE_SIZE][MAZE_SIZE];

// Create a stack to store the cells that have been visited
int stack[MAZE_SIZE * MAZE_SIZE];
int stack_top = 0;

// Function to initialize the maze
void init_maze() {
  // Set all cells to empty
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = CELL_EMPTY;
    }
  }

  // Set the outer walls to be walls
  for (int i = 0; i < MAZE_SIZE; i++) {
    maze[i][0] = CELL_WALL;
    maze[i][MAZE_SIZE - 1] = CELL_WALL;
  }
  for (int j = 0; j < MAZE_SIZE; j++) {
    maze[0][j] = CELL_WALL;
    maze[MAZE_SIZE - 1][j] = CELL_WALL;
  }
}

// Function to push a cell onto the stack
void push(int x, int y) {
  stack[stack_top++] = x;
  stack[stack_top++] = y;
}

// Function to pop a cell from the stack
void pop(int *x, int *y) {
  *x = stack[--stack_top];
  *y = stack[--stack_top];
}

// Function to generate the maze using the depth-first search algorithm
void generate_maze() {
  // Initialize the maze
  init_maze();

  // Set the starting position
  int x = 1;
  int y = 1;

  // Push the starting position onto the stack
  push(x, y);

  // While the stack is not empty
  while (stack_top > 0) {
    // Pop the top cell from the stack
    pop(&x, &y);

    // Mark the cell as visited
    maze[x][y] = CELL_VISITED;

    // Get a list of all the unvisited neighbors of the cell
    int neighbors[4];
    int num_neighbors = 0;
    if (maze[x - 1][y] == CELL_EMPTY) {
      neighbors[num_neighbors++] = DIR_NORTH;
    }
    if (maze[x + 1][y] == CELL_EMPTY) {
      neighbors[num_neighbors++] = DIR_SOUTH;
    }
    if (maze[x][y - 1] == CELL_EMPTY) {
      neighbors[num_neighbors++] = DIR_WEST;
    }
    if (maze[x][y + 1] == CELL_EMPTY) {
      neighbors[num_neighbors++] = DIR_EAST;
    }

    // If there are any unvisited neighbors
    if (num_neighbors > 0) {
      // Choose a random neighbor
      int dir = neighbors[rand() % num_neighbors];

      // Move to the neighbor
      switch (dir) {
        case DIR_NORTH:
          x--;
          break;
        case DIR_SOUTH:
          x++;
          break;
        case DIR_WEST:
          y--;
          break;
        case DIR_EAST:
          y++;
          break;
      }

      // Push the neighbor onto the stack
      push(x, y);
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      switch (maze[i][j]) {
        case CELL_EMPTY:
          printf(" ");
          break;
        case CELL_WALL:
          printf("#");
          break;
        case CELL_VISITED:
          printf(".");
          break;
      }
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