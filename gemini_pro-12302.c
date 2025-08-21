//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

// Define the maze size
#define MAZE_SIZE 10

// Define the possible directions
typedef enum {
  NORTH = 1,
  EAST = 2,
  SOUTH = 3,
  WEST = 4
} Direction;

// Define the maze itself
int maze[MAZE_SIZE][MAZE_SIZE] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the starting point
int start_x = 1;
int start_y = 1;

// Define the ending point
int end_x = 8;
int end_y = 8;

// Define the stack for DFS
int stack[MAZE_SIZE * MAZE_SIZE];
int top = -1;

// Initialize the stack
void init_stack() {
  top = -1;
}

// Push an element to the stack
void push(int x, int y) {
  stack[++top] = x;
  stack[++top] = y;
}

// Pop an element from the stack
void pop(int *x, int *y) {
  *y = stack[top--];
  *x = stack[top--];
}

// Check if the stack is empty
int is_empty() {
  return top == -1;
}

// Check if the given coordinates are valid
int is_valid(int x, int y) {
  return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == 0;
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

// Find the path using DFS
int find_path() {
  // Initialize the stack
  init_stack();

  // Push the starting point to the stack
  push(start_x, start_y);

  // While the stack is not empty
  while (!is_empty()) {
    // Pop the top element from the stack
    int x, y;
    pop(&x, &y);

    // Check if the current coordinates are the ending point
    if (x == end_x && y == end_y) {
      return 1;
    }

    // Check if the current coordinates are valid
    if (is_valid(x, y)) {
      // Mark the current coordinates as visited
      maze[x][y] = 2;

      // Push the possible next steps to the stack
      push(x + 1, y); // East
      push(x, y + 1); // South
      push(x - 1, y); // West
      push(x, y - 1); // North
    }
  }

  // No path found
  return 0;
}

int main() {
  // Print the maze
  print_maze();

  // Find the path
  int found = find_path();

  // Print the result
  if (found) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}