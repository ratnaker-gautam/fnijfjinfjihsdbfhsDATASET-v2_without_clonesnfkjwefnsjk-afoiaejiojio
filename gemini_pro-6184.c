//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generateMaze() {
  // Initialize the maze with walls
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Set the starting and ending points
  maze[0][0] = 0;
  maze[HEIGHT - 1][WIDTH - 1] = 0;

  // Create a stack to store the cells that have been visited
  int stack[WIDTH * HEIGHT];
  int top = -1;

  // Push the starting point onto the stack
  stack[++top] = 0;

  // While the stack is not empty
  while (top >= 0) {
    // Pop the top cell from the stack
    int cell = stack[top--];

    // Get the coordinates of the cell
    int x = cell % WIDTH;
    int y = cell / WIDTH;

    // Mark the cell as visited
    maze[y][x] = 0;

    // Get a list of the unvisited neighbors of the cell
    int neighbors[4];
    int numNeighbors = 0;
    if (x > 0 && maze[y][x - 1] == 1) {
      neighbors[numNeighbors++] = cell - 1;
    }
    if (y > 0 && maze[y - 1][x] == 1) {
      neighbors[numNeighbors++] = cell - WIDTH;
    }
    if (x < WIDTH - 1 && maze[y][x + 1] == 1) {
      neighbors[numNeighbors++] = cell + 1;
    }
    if (y < HEIGHT - 1 && maze[y + 1][x] == 1) {
      neighbors[numNeighbors++] = cell + WIDTH;
    }

    // If there are any unvisited neighbors, push them onto the stack
    if (numNeighbors > 0) {
      int nextCell = neighbors[rand() % numNeighbors];
      stack[++top] = nextCell;
    }
  }
}

void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  generateMaze();
  printMaze();
  return 0;
}