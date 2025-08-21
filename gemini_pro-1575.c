//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the possible directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the cell states
#define UNVISITED 0
#define VISITED 1

// Define the maze structure
typedef struct {
  int grid[GRID_SIZE][GRID_SIZE];
  int visited[GRID_SIZE][GRID_SIZE];
} Maze;

// Initialize the maze
void initMaze(Maze *maze) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      maze->grid[i][j] = 0;
      maze->visited[i][j] = UNVISITED;
    }
  }
}

// Generate the maze using DFS
void generateMaze(Maze *maze) {
  // Initialize the stack
  int stack[GRID_SIZE * GRID_SIZE];
  int top = 0;

  // Push the starting cell onto the stack
  stack[top++] = 0;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--top];

    // Mark the cell as visited
    maze->visited[cell / GRID_SIZE][cell % GRID_SIZE] = VISITED;

    // Get the current cell's coordinates
    int x = cell / GRID_SIZE;
    int y = cell % GRID_SIZE;

    // Get a random direction
    int direction = rand() % 4;

    // Try each direction until one is found that has not been visited
    for (int i = 0; i < 4; i++) {
      // Get the next direction
      int nextDirection = (direction + i) % 4;

      // Get the coordinates of the next cell
      int nextX = x;
      int nextY = y;

      // Move in the next direction
      switch (nextDirection) {
        case NORTH:
          nextX--;
          break;
        case EAST:
          nextY++;
          break;
        case SOUTH:
          nextX++;
          break;
        case WEST:
          nextY--;
          break;
      }

      // Check if the next cell is within the grid and has not been visited
      if (nextX >= 0 && nextX < GRID_SIZE && nextY >= 0 && nextY < GRID_SIZE && maze->visited[nextX][nextY] == UNVISITED) {
        // Push the next cell onto the stack
        stack[top++] = nextX * GRID_SIZE + nextY;

        // Remove the wall between the current cell and the next cell
        maze->grid[x][y] |= (1 << nextDirection);
        maze->grid[nextX][nextY] |= (1 << ((nextDirection + 2) % 4));

        // Break out of the loop
        break;
      }
    }
  }
}

// Print the maze
void printMaze(Maze *maze) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Print the top wall
      if (i == 0) {
        printf("+");
      } else {
        printf(maze->grid[i][j] & (1 << NORTH) ? " " : "+");
      }

      // Print the left wall
      if (j == 0) {
        printf("+");
      } else {
        printf(maze->grid[i][j] & (1 << WEST) ? " " : "+");
      }
    }

    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a maze
  Maze maze;

  // Initialize the maze
  initMaze(&maze);

  // Generate the maze
  generateMaze(&maze);

  // Print the maze
  printMaze(&maze);

  return 0;
}