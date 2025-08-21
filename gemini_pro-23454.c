//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze as a 2D array of characters.
// '0' represents an open space, '1' represents a wall.
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the start and end points of the maze.
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// Define a stack to store the path.
struct node {
  int x;
  int y;
};

struct node stack[100];
int top = 0;

// Push a node onto the stack.
void push(int x, int y) {
  stack[top].x = x;
  stack[top].y = y;
  top++;
}

// Pop a node from the stack.
struct node pop() {
  top--;
  return stack[top];
}

// Check if a node is valid.
int is_valid(int x, int y) {
  return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == '0';
}

// Print the maze.
void print_maze() {
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      printf("%c", maze[y][x]);
    }
    printf("\n");
  }
}

// Solve the maze.
int solve_maze() {
  // Push the start node onto the stack.
  push(start_x, start_y);

  while (top > 0) {
    // Pop the current node from the stack.
    struct node current = pop();

    // Check if the current node is the end node.
    if (current.x == end_x && current.y == end_y) {
      return 1;
    }

    // Mark the current node as visited.
    maze[current.y][current.x] = 'V';

    // Push the neighbors of the current node onto the stack.
    if (is_valid(current.x + 1, current.y)) {
      push(current.x + 1, current.y);
    }
    if (is_valid(current.x - 1, current.y)) {
      push(current.x - 1, current.y);
    }
    if (is_valid(current.x, current.y + 1)) {
      push(current.x, current.y + 1);
    }
    if (is_valid(current.x, current.y - 1)) {
      push(current.x, current.y - 1);
    }
  }

  // No path was found.
  return 0;
}

int main() {
  // Print the original maze.
  printf("Original maze:\n");
  print_maze();

  // Solve the maze.
  int success = solve_maze();

  // Print the solved maze.
  printf("Solved maze:\n");
  print_maze();

  return 0;
}