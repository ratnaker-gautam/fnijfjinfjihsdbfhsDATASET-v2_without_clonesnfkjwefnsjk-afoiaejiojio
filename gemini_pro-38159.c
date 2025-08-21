//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

// Define the possible directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Create a 2D array to represent the maze
int maze[MAZE_WIDTH][MAZE_HEIGHT];

// Create a stack to store the cells that have been visited
int stack[MAZE_WIDTH * MAZE_HEIGHT];
int top = 0;

// Function to initialize the maze
void init_maze() {
  // Set all cells to be walls
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = 1;
    }
  }

  // Set the starting cell to be open
  maze[0][0] = 0;

  // Push the starting cell onto the stack
  stack[top++] = 0;
}

// Function to generate the maze
void generate_maze() {
  while (top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--top];

    // Get the coordinates of the cell
    int x = cell % MAZE_WIDTH;
    int y = cell / MAZE_WIDTH;

    // Get a random direction
    int direction = rand() % 4;

    // Try to move in the random direction
    switch (direction) {
      case NORTH:
        if (y > 0 && maze[x][y - 1] == 1) {
          // Move north
          maze[x][y - 1] = 0;
          stack[top++] = cell - MAZE_WIDTH;
        }
        break;
      case EAST:
        if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == 1) {
          // Move east
          maze[x + 1][y] = 0;
          stack[top++] = cell + 1;
        }
        break;
      case SOUTH:
        if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == 1) {
          // Move south
          maze[x][y + 1] = 0;
          stack[top++] = cell + MAZE_WIDTH;
        }
        break;
      case WEST:
        if (x > 0 && maze[x - 1][y] == 1) {
          // Move west
          maze[x - 1][y] = 0;
          stack[top++] = cell - 1;
        }
        break;
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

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