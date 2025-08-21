//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze
int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
  { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
  { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
  { 1, 0, 1, 1, 1, 1, 1, 1, 0, 1 },
  { 1, 0, 1, 0, 0, 0, 0, 0, 0, 1 },
  { 1, 0, 1, 0, 1, 1, 1, 1, 0, 1 },
  { 1, 0, 1, 0, 1, 0, 0, 0, 0, 1 },
  { 1, 0, 1, 0, 1, 0, 1, 1, 0, 1 },
  { 1, 0, 1, 0, 1, 0, 1, 0, 0, 1 },
  { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
  { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
};

// Define the directions
int dx[] = { 0, 1, 0, -1 };
int dy[] = { 1, 0, -1, 0 };

// Define the stack
typedef struct {
  int x;
  int y;
} stack_element;

stack_element stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

// Function to push an element onto the stack
void push(stack_element element) {
  stack[stack_top++] = element;
}

// Function to pop an element from the stack
stack_element pop() {
  return stack[--stack_top];
}

// Function to check if a cell is valid
bool is_valid(int x, int y) {
  return (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == 0);
}

// Function to find a path through the maze
bool find_path(int start_x, int start_y, int end_x, int end_y) {
  // Push the starting cell onto the stack
  push((stack_element){ start_x, start_y });

  // While the stack is not empty
  while (stack_top > 0) {
    // Pop the top cell from the stack
    stack_element current_cell = pop();

    // Check if the current cell is the end cell
    if (current_cell.x == end_x && current_cell.y == end_y) {
      return true;
    }

    // For each direction
    for (int i = 0; i < 4; i++) {
      // Get the next cell in the direction
      int next_x = current_cell.x + dx[i];
      int next_y = current_cell.y + dy[i];

      // Check if the next cell is valid
      if (is_valid(next_x, next_y)) {
        // Push the next cell onto the stack
        push((stack_element){ next_x, next_y });
      }
    }
  }

  // No path was found
  return false;
}

// Main function
int main() {
  // Find a path from the starting cell to the end cell
  bool path_found = find_path(1, 1, MAZE_WIDTH - 2, MAZE_HEIGHT - 2);

  // Print the result
  if (path_found) {
    printf("A path was found!\n");
  } else {
    printf("No path was found.\n");
  }

  return 0;
}