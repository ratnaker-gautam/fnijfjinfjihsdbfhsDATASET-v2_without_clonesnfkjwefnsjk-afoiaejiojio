//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH  20
#define MAZE_HEIGHT 20

// Directions
#define NORTH 0
#define EAST  1
#define SOUTH 2
#define WEST  3

// Cell states
#define UNVISITED 0
#define VISITED   1

// Maze representation
int maze[MAZE_HEIGHT][MAZE_WIDTH];

// Stack for DFS
int stack[MAZE_HEIGHT * MAZE_WIDTH];
int stack_size = 0;

// Initialize the maze
void init_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = UNVISITED;
    }
  }
}

// Push a cell onto the stack
void push(int x, int y) {
  stack[stack_size++] = x * MAZE_WIDTH + y;
}

// Pop a cell from the stack
void pop(int *x, int *y) {
  *x = stack[--stack_size] / MAZE_WIDTH;
  *y = stack[stack_size] % MAZE_WIDTH;
}

// Get a random direction
int get_random_direction() {
  return rand() % 4;
}

// Check if a cell has a neighbor in a given direction
int has_neighbor(int x, int y, int direction) {
  switch (direction) {
    case NORTH:
      return y > 0 && maze[y - 1][x] == UNVISITED;
    case EAST:
      return x < MAZE_WIDTH - 1 && maze[y][x + 1] == UNVISITED;
    case SOUTH:
      return y < MAZE_HEIGHT - 1 && maze[y + 1][x] == UNVISITED;
    case WEST:
      return x > 0 && maze[y][x - 1] == UNVISITED;
  }
  return 0;
}

// Generate the maze using DFS
void generate_maze() {
  srand(time(NULL));

  // Start at a random cell
  int x = rand() % MAZE_WIDTH;
  int y = rand() % MAZE_HEIGHT;

  // Push the starting cell onto the stack
  push(x, y);

  // While there are still unvisited cells
  while (stack_size > 0) {
    // Pop a cell from the stack
    pop(&x, &y);

    // Mark the cell as visited
    maze[y][x] = VISITED;

    // Get a random direction
    int direction = get_random_direction();

    // While there is a neighbor in the random direction
    while (has_neighbor(x, y, direction)) {
      // Move in the random direction
      switch (direction) {
        case NORTH:
          y--;
          break;
        case EAST:
          x++;
          break;
        case SOUTH:
          y++;
          break;
        case WEST:
          x--;
          break;
      }

      // Mark the neighbor as visited
      maze[y][x] = VISITED;

      // Push the neighbor onto the stack
      push(x, y);

      // Get a new random direction
      direction = get_random_direction();
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (maze[i][j] == UNVISITED) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  init_maze();
  generate_maze();
  print_maze();

  return 0;
}