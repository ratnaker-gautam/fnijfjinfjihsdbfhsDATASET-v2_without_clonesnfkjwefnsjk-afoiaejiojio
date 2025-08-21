//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[HEIGHT][WIDTH];

void generateMaze() {
  int i, j;

  // Initialize maze to all 1s
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create a stack of cells to visit
  int stack[HEIGHT * WIDTH];
  int top = 0;

  // Start at a random cell
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;

  // Push the starting cell onto the stack
  stack[top++] = y * WIDTH + x;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--top];

    // Get the coordinates of the cell
    y = cell / WIDTH;
    x = cell % WIDTH;

    // Mark the cell as visited
    maze[y][x] = 0;

    // Get the neighbors of the cell
    int neighbors[4];
    int numNeighbors = 0;

    if (y > 0 && maze[y - 1][x] == 1) {
      neighbors[numNeighbors++] = (y - 1) * WIDTH + x;
    }
    if (x < WIDTH - 1 && maze[y][x + 1] == 1) {
      neighbors[numNeighbors++] = y * WIDTH + x + 1;
    }
    if (y < HEIGHT - 1 && maze[y + 1][x] == 1) {
      neighbors[numNeighbors++] = (y + 1) * WIDTH + x;
    }
    if (x > 0 && maze[y][x - 1] == 1) {
      neighbors[numNeighbors++] = y * WIDTH + x - 1;
    }

    // If the cell has any neighbors, push one of them onto the stack
    if (numNeighbors > 0) {
      int neighbor = neighbors[rand() % numNeighbors];
      stack[top++] = neighbor;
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
        printf(" ");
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