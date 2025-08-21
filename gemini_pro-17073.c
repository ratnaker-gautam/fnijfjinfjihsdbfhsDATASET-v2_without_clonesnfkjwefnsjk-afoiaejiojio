//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maze dimensions
#define WIDTH 50
#define HEIGHT 30

// Define the possible directions
enum Direction {
  UP,
  DOWN,
  LEFT,
  RIGHT
};

// Define the maze structure
struct Maze {
  int grid[WIDTH][HEIGHT];
};

// Prototypes
void generateMaze(struct Maze *maze);
void printMaze(struct Maze *maze);
int isSafe(struct Maze *maze, int x, int y);

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the maze
  struct Maze maze;

  // Generate the maze
  generateMaze(&maze);

  // Print the maze
  printMaze(&maze);

  return 0;
}

void generateMaze(struct Maze *maze) {
  // Initialize the maze to all walls
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze->grid[i][j] = 1;
    }
  }

  // Create the starting point
  int startX = rand() % WIDTH;
  int startY = rand() % HEIGHT;

  // Set the starting point to open
  maze->grid[startX][startY] = 0;

  // Create the stack
  int stack[WIDTH * HEIGHT][2];
  int stackTop = 0;

  // Push the starting point onto the stack
  stack[stackTop][0] = startX;
  stack[stackTop][1] = startY;

  // While the stack is not empty
  while (stackTop > 0) {
    // Pop the top of the stack
    int x = stack[stackTop][0];
    int y = stack[stackTop][1];
    stackTop--;

    // Shuffle the directions
    int directions[4] = {UP, DOWN, LEFT, RIGHT};
    for (int i = 0; i < 4; i++) {
      int j = rand() % 4;
      int temp = directions[i];
      directions[i] = directions[j];
      directions[j] = temp;
    }

    // Try each direction
    for (int i = 0; i < 4; i++) {
      int newX = x;
      int newY = y;

      // Get the next direction
      switch (directions[i]) {
        case UP:
          newY--;
          break;
        case DOWN:
          newY++;
          break;
        case LEFT:
          newX--;
          break;
        case RIGHT:
          newX++;
          break;
      }

      // If the next direction is safe
      if (isSafe(maze, newX, newY)) {
        // Set the next direction to open
        maze->grid[newX][newY] = 0;

        // Push the next direction onto the stack
        stack[stackTop][0] = newX;
        stack[stackTop][1] = newY;
        stackTop++;
      }
    }
  }
}

void printMaze(struct Maze *maze) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze->grid[i][j] == 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int isSafe(struct Maze *maze, int x, int y) {
  return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze->grid[x][y] == 1;
}