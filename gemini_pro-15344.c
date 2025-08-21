//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a path.
char maze[WIDTH][HEIGHT];

// This function generates a random maze using the recursive backtracker algorithm.
void generateMaze() {
  // Initialize the maze to all walls.
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = '#';
    }
  }

  // Choose a random starting cell.
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;

  // Create a stack to store the cells that have been visited.
  struct cell {
    int x;
    int y;
  };
  struct cell stack[WIDTH * HEIGHT];
  int stackSize = 0;

  // Push the starting cell onto the stack.
  stack[stackSize++] = (struct cell){x, y};

  // While the stack is not empty, continue generating the maze.
  while (stackSize > 0) {
    // Pop the top cell from the stack.
    struct cell current = stack[--stackSize];

    // Mark the current cell as a path.
    maze[current.x][current.y] = ' ';

    // Get a list of the adjacent cells that have not been visited.
    struct cell adjacentCells[4];
    int adjacentCellCount = 0;
    if (current.x > 0 && maze[current.x - 1][current.y] == '#') {
      adjacentCells[adjacentCellCount++] = (struct cell){current.x - 1, current.y};
    }
    if (current.y > 0 && maze[current.x][current.y - 1] == '#') {
      adjacentCells[adjacentCellCount++] = (struct cell){current.x, current.y - 1};
    }
    if (current.x < WIDTH - 1 && maze[current.x + 1][current.y] == '#') {
      adjacentCells[adjacentCellCount++] = (struct cell){current.x + 1, current.y};
    }
    if (current.y < HEIGHT - 1 && maze[current.x][current.y + 1] == '#') {
      adjacentCells[adjacentCellCount++] = (struct cell){current.x, current.y + 1};
    }

    // If there are any adjacent cells that have not been visited, choose one randomly and push it onto the stack.
    if (adjacentCellCount > 0) {
      int index = rand() % adjacentCellCount;
      stack[stackSize++] = adjacentCells[index];
    }
  }
}

// This function prints the maze to the console.
void printMaze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate the maze.
  generateMaze();

  // Print the maze to the console.
  printMaze();

  return 0;
}