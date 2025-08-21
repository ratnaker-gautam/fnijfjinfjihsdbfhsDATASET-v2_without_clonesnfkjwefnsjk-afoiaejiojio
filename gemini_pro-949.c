//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 21

// Define the directions
enum Direction {
  NORTH,
  EAST,
  SOUTH,
  WEST
};

// Define the cell states
enum CellState {
  WALL,
  OPEN,
  VISITED
};

// Create the maze grid
int maze[MAZE_SIZE][MAZE_SIZE];

// Create the stack to store the cells to be visited
int stack[MAZE_SIZE * MAZE_SIZE];
int stack_top = -1;

// Initialize the maze with walls
void initialize_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = WALL;
    }
  }
}

// Push a cell onto the stack
void push(int x, int y) {
  stack[++stack_top] = x | (y << 16);
}

// Pop a cell from the stack
void pop(int *x, int *y) {
  *x = stack[stack_top] & 0xFFFF;
  *y = stack[stack_top--] >> 16;
}

// Get a random direction
enum Direction get_random_direction() {
  return rand() % 4;
}

// Generate the maze using depth-first search
void generate_maze() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the maze
  initialize_maze();

  // Set the starting cell
  int x = 1;
  int y = 1;

  // Push the starting cell onto the stack
  push(x, y);

  // While the stack is not empty
  while (stack_top >= 0) {
    // Pop a cell from the stack
    pop(&x, &y);

    // Mark the cell as visited
    maze[y][x] = VISITED;

    // Get a list of unvisited neighboring cells
    int neighbors[4];
    int num_neighbors = 0;
    if (y > 0 && maze[y - 1][x] == WALL) {
      neighbors[num_neighbors++] = NORTH;
    }
    if (x < MAZE_SIZE - 1 && maze[y][x + 1] == WALL) {
      neighbors[num_neighbors++] = EAST;
    }
    if (y < MAZE_SIZE - 1 && maze[y + 1][x] == WALL) {
      neighbors[num_neighbors++] = SOUTH;
    }
    if (x > 0 && maze[y][x - 1] == WALL) {
      neighbors[num_neighbors++] = WEST;
    }

    // If there are unvisited neighboring cells
    if (num_neighbors > 0) {
      // Choose a random unvisited neighboring cell
      int direction = get_random_direction();
      while (maze[y + (direction == NORTH ? -1 : direction == SOUTH ? 1 : 0)][x + (direction == EAST ? 1 : direction == WEST ? -1 : 0)] != WALL) {
        direction = get_random_direction();
      }

      // Push the chosen cell onto the stack
      push(x + (direction == EAST ? 1 : direction == WEST ? -1 : 0), y + (direction == NORTH ? -1 : direction == SOUTH ? 1 : 0));

      // Open the wall between the current cell and the chosen cell
      maze[y + (direction == NORTH ? -1 : direction == SOUTH ? 1 : 0)][x + (direction == EAST ? 1 : direction == WEST ? -1 : 0)] = OPEN;
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      switch (maze[i][j]) {
        case WALL:
          printf("#");
          break;
        case OPEN:
          printf(" ");
          break;
        case VISITED:
          printf(".");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  return 0;
}