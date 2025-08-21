//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15

int maze[HEIGHT][WIDTH];

void generateMaze() {
  int i, j;

  // Initialize the maze to all walls
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create a stack to store the cells that have been visited
  int stack[HEIGHT * WIDTH];
  int top = 0;

  // Push the starting cell onto the stack
  stack[top++] = 0;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--top];

    // Mark the cell as visited
    maze[cell / WIDTH][cell % WIDTH] = 0;

    // Get the neighbors of the cell
    int neighbors[4];
    neighbors[0] = cell - WIDTH; // North
    neighbors[1] = cell + 1;     // East
    neighbors[2] = cell + WIDTH; // South
    neighbors[3] = cell - 1;     // West

    // Shuffle the neighbors
    for (i = 0; i < 4; i++) {
      int r = rand() % 4;
      int temp = neighbors[i];
      neighbors[i] = neighbors[r];
      neighbors[r] = temp;
    }

    // For each neighbor
    for (i = 0; i < 4; i++) {
      // If the neighbor is within the bounds of the maze
      if (neighbors[i] >= 0 && neighbors[i] < HEIGHT * WIDTH && maze[neighbors[i] / WIDTH][neighbors[i] % WIDTH] == 1) {
        // Push the neighbor onto the stack
        stack[top++] = neighbors[i];
      }
    }
  }
}

void printMaze() {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the maze
  generateMaze();

  // Print the maze
  printMaze();

  return 0;
}