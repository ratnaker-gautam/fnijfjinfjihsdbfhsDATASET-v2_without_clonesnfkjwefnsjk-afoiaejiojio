//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// The maze is represented as a 2D array of cells.
// Each cell is either a wall or a path.
char maze[WIDTH][HEIGHT];

// The following function generates a random maze using the recursive backtracking algorithm.
void generateMaze() {
  // Initialize the maze to all walls.
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a stack to store the cells that have been visited.
  int stack[WIDTH * HEIGHT];
  int top = 0;

  // Start at the top-left corner of the maze.
  int x = 0;
  int y = 0;

  // Push the current cell onto the stack.
  stack[top++] = x + y * WIDTH;

  // While the stack is not empty, keep generating the maze.
  while (top > 0) {
    // Pop the top cell from the stack.
    int cell = stack[--top];

    // Get the x and y coordinates of the cell.
    x = cell % WIDTH;
    y = cell / WIDTH;

    // Mark the cell as a path.
    maze[x][y] = ' ';

    // Get a list of all the neighboring cells that have not been visited.
    int neighbors[4];
    int numNeighbors = 0;
    if (x > 0 && maze[x - 1][y] == '#') {
      neighbors[numNeighbors++] = (x - 1) + y * WIDTH;
    }
    if (y > 0 && maze[x][y - 1] == '#') {
      neighbors[numNeighbors++] = x + (y - 1) * WIDTH;
    }
    if (x < WIDTH - 1 && maze[x + 1][y] == '#') {
      neighbors[numNeighbors++] = (x + 1) + y * WIDTH;
    }
    if (y < HEIGHT - 1 && maze[x][y + 1] == '#') {
      neighbors[numNeighbors++] = x + (y + 1) * WIDTH;
    }

    // If there are any unvisited neighbors, choose one at random and push it onto the stack.
    if (numNeighbors > 0) {
      int nextCell = neighbors[rand() % numNeighbors];
      stack[top++] = nextCell;
    }
  }
}

// The following function prints the maze to the console.
void printMaze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Generate the maze.
  generateMaze();

  // Print the maze to the console.
  printMaze();

  return 0;
}