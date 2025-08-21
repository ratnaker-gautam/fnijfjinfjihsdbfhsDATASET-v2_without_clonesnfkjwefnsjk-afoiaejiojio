//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Size of the maze
#define MAZE_SIZE 10

// The maze itself
int maze[MAZE_SIZE][MAZE_SIZE] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// The starting position
int start_x = 1, start_y = 1;

// The ending position
int end_x = MAZE_SIZE - 2, end_y = MAZE_SIZE - 2;

// A stack to store the positions that have been visited
int stack_x[MAZE_SIZE * MAZE_SIZE], stack_y[MAZE_SIZE * MAZE_SIZE];
int stack_top = 0;

// A function to check if a position is valid
bool is_valid(int x, int y) {
  return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == 0;
}

// A function to push a position onto the stack
void push(int x, int y) {
  stack_x[stack_top] = x;
  stack_y[stack_top] = y;
  stack_top++;
}

// A function to pop a position from the stack
void pop(int *x, int *y) {
  stack_top--;
  *x = stack_x[stack_top];
  *y = stack_y[stack_top];
}

// A function to find the path from the starting position to the ending position
bool find_path() {
  // Push the starting position onto the stack
  push(start_x, start_y);

  // While the stack is not empty
  while (stack_top > 0) {
    // Pop the top position from the stack
    int x, y;
    pop(&x, &y);

    // If the current position is the ending position, return true
    if (x == end_x && y == end_y) {
      return true;
    }

    // If the current position is not the ending position, check the adjacent positions
    if (is_valid(x - 1, y)) {
      push(x - 1, y);
    }
    if (is_valid(x + 1, y)) {
      push(x + 1, y);
    }
    if (is_valid(x, y - 1)) {
      push(x, y - 1);
    }
    if (is_valid(x, y + 1)) {
      push(x, y + 1);
    }
  }

  // If the stack is empty, return false
  return false;
}

// A function to print the path from the starting position to the ending position
void print_path() {
  // Create a stack to store the path
  int path_x[MAZE_SIZE * MAZE_SIZE], path_y[MAZE_SIZE * MAZE_SIZE];
  int path_top = 0;

  // Push the ending position onto the stack
  push(end_x, end_y);

  // While the stack is not empty
  while (stack_top > 0) {
    // Pop the top position from the stack
    int x, y;
    pop(&x, &y);

    // Push the current position onto the path stack
    path_x[path_top] = x;
    path_y[path_top] = y;
    path_top++;

    // If the current position is the starting position, break
    if (x == start_x && y == start_y) {
      break;
    }

    // Check the adjacent positions to find the next position in the path
    if (is_valid(x - 1, y) && (x - 1 == path_x[path_top - 1] && y == path_y[path_top - 1])) {
      push(x - 1, y);
    }
    if (is_valid(x + 1, y) && (x + 1 == path_x[path_top - 1] && y == path_y[path_top - 1])) {
      push(x + 1, y);
    }
    if (is_valid(x, y - 1) && (x == path_x[path_top - 1] && y - 1 == path_y[path_top - 1])) {
      push(x, y - 1);
    }
    if (is_valid(x, y + 1) && (x == path_x[path_top - 1] && y + 1 == path_y[path_top - 1])) {
      push(x, y + 1);
    }
  }

  // Print the path from the starting position to the ending position
  for (int i = path_top - 1; i >= 0; i--) {
    printf("(%d, %d)\n", path_x[i], path_y[i]);
  }
}

// The main function
int main() {
  // Find the path from the starting position to the ending position
  bool path_found = find_path();

  // If the path was found, print it
  if (path_found) {
    printf("Path found:\n");
    print_path();
  } else {
    printf("No path found.\n");
  }

  return 0;
}