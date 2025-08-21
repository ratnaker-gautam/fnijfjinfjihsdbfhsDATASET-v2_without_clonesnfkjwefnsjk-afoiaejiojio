//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// The maze is represented as a 2D array of characters.
char maze[ROWS][COLS];

// Function to generate a random maze.
void generateMaze() {
  // Initialize the maze to all walls.
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a stack to store the cells that have been visited.
  int stack[ROWS * COLS];
  int top = 0;

  // Start at the top-left corner of the maze.
  int x = 0;
  int y = 0;

  // While there are still cells to visit, keep going.
  while (top > 0) {
    // If the current cell has any unvisited neighbors, choose one randomly.
    int neighbors[4];
    int numNeighbors = 0;
    if (x > 0 && maze[x - 1][y] == '#') {
      neighbors[numNeighbors++] = -1;
    }
    if (x < ROWS - 1 && maze[x + 1][y] == '#') {
      neighbors[numNeighbors++] = 1;
    }
    if (y > 0 && maze[x][y - 1] == '#') {
      neighbors[numNeighbors++] = -10;
    }
    if (y < COLS - 1 && maze[x][y + 1] == '#') {
      neighbors[numNeighbors++] = 10;
    }

    if (numNeighbors > 0) {
      int randomNeighbor = neighbors[rand() % numNeighbors];
      x += randomNeighbor / abs(randomNeighbor);
      y += randomNeighbor % abs(randomNeighbor);
      maze[x][y] = ' ';
      stack[top++] = x * COLS + y;
    } else {
      // If the current cell has no unvisited neighbors, pop it from the stack.
      top--;
      x = stack[top] / COLS;
      y = stack[top] % COLS;
    }
  }
}

// Function to print the maze to the console.
void printMaze() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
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