//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: active
#include <stdlib.h>
#include <time.h>

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array of integers to store the maze
  int **maze = NULL;
  maze = (int **)malloc(10 * sizeof(int *));
  for (int i = 0; i < 10; i++) {
    maze[i] = (int *)malloc(10 * sizeof(int));
  }

  // Generate the maze
  generateMaze(maze);

  // Print the maze
  printMaze(maze);

  // Free the memory allocated for the maze
  for (int i = 0; i < 10; i++) {
    free(maze[i]);
  }
  free(maze);

  return 0;
}

void generateMaze(int **maze) {
  // Set the default values for the maze
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      maze[i][j] = 0;
    }
  }

  // Create a random number between 0 and 9
  int x = rand() % 10;

  // Set the cell at (x, x) to 1
  maze[x][x] = 1;

  // Recursively generate the maze
  generateMazeRecursive(maze, x, x);
}

void generateMazeRecursive(int **maze, int x, int y) {
  // If the cell at (x, y) is already 1 or if it is on the border of the maze, return
  if (maze[x][y] == 1 || x == 0 || y == 0 || x == 9 || y == 9) {
    return;
  }

  // Set the cell at (x, y) to 1
  maze[x][y] = 1;

  // Recursively generate the maze
  generateMazeRecursive(maze, x - 1, y);
  generateMazeRecursive(maze, x + 1, y);
  generateMazeRecursive(maze, x, y - 1);
  generateMazeRecursive(maze, x, y + 1);
}

void printMaze(int **maze) {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}