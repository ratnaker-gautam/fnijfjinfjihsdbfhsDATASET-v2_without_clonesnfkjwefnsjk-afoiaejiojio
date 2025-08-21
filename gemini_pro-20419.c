//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// The maze is represented as a 2D array of integers.
// Each cell can have one of the following values:
// 0: Open cell
// 1: Wall
// 2: Starting point
// 3: Ending point
int maze[WIDTH][HEIGHT];

// The stack is used to keep track of the cells that have been visited.
int stack[WIDTH * HEIGHT];
int top = 0;

// The following function initializes the maze.
void init_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = 1; // Set all cells to walls
    }
  }

  // Create a starting point
  maze[0][0] = 2;

  // Create an ending point
  maze[WIDTH - 1][HEIGHT - 1] = 3;
}

// The following function pushes a cell onto the stack.
void push(int i, int j) {
  stack[top++] = i;
  stack[top++] = j;
}

// The following function pops a cell from the stack.
void pop(int *i, int *j) {
  *j = stack[--top];
  *i = stack[--top];
}

// The following function generates a maze using a depth-first search algorithm.
void generate_maze() {
  int i, j, k;
  int dx[] = {0, 1, 0, -1};
  int dy[] = {1, 0, -1, 0};

  // Start at the starting point
  i = 0;
  j = 0;

  // While the stack is not empty
  while (top > 0) {
    // Push the current cell onto the stack
    push(i, j);

    // Mark the current cell as visited
    maze[i][j] = 0;

    // Find a random unvisited neighbor
    do {
      k = rand() % 4;
    } while (maze[i + dx[k]][j + dy[k]] != 1);

    // Move to the neighbor
    i += dx[k];
    j += dy[k];
  }
}

// The following function prints the maze to the console.
void print_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      switch (maze[i][j]) {
        case 0:
          printf(" ");
          break;
        case 1:
          printf("#");
          break;
        case 2:
          printf("S");
          break;
        case 3:
          printf("E");
          break;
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