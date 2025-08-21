//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

int maze[HEIGHT][WIDTH];

void generateMaze() {
  // Initialize the maze with walls
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create a stack to store the cells that have been visited
  int stack[HEIGHT * WIDTH];
  int top = 0;

  // Start at the top-left corner and push it onto the stack
  int currentRow = 0;
  int currentCol = 0;
  stack[top++] = currentRow * WIDTH + currentCol;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell off the stack
    int index = stack[--top];
    currentRow = index / WIDTH;
    currentCol = index % WIDTH;

    // If the current cell has not been visited
    if (maze[currentRow][currentCol] == 1) {
      // Mark the current cell as visited
      maze[currentRow][currentCol] = 0;

      // Push the unvisited neighbors of the current cell onto the stack
      if (currentRow > 0 && maze[currentRow - 1][currentCol] == 1) {
        stack[top++] = (currentRow - 1) * WIDTH + currentCol;
      }
      if (currentCol > 0 && maze[currentRow][currentCol - 1] == 1) {
        stack[top++] = currentRow * WIDTH + (currentCol - 1);
      }
      if (currentRow < HEIGHT - 1 && maze[currentRow + 1][currentCol] == 1) {
        stack[top++] = (currentRow + 1) * WIDTH + currentCol;
      }
      if (currentCol < WIDTH - 1 && maze[currentRow][currentCol + 1] == 1) {
        stack[top++] = currentRow * WIDTH + (currentCol + 1);
      }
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