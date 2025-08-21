//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array to store the maze
  int **maze = NULL;
  int rows = 10;
  int cols = 10;
  maze = malloc(rows * sizeof(int *) + cols * sizeof(int));
  for (int r = 0; r < rows; r++) {
    maze[r] = malloc(cols * sizeof(int));
  }

  // Generate the maze
  generateMaze(maze, rows, cols);

  // Print the maze
  printMaze(maze, rows, cols);

  // Free the memory allocated for the maze
  freeMaze(maze, rows, cols);

  return 0;
}

void generateMaze(int **maze, int rows, int cols) {
  // Set the walls of the maze
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      maze[r][c] = 1;
    }
  }

  // Create the passages
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      if (rand() % 2 == 0) {
        maze[r][c] = 0;
      }
    }
  }
}

void printMaze(int **maze, int rows, int cols) {
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      printf("%d ", maze[r][c]);
    }
    printf("\n");
  }
}

void freeMaze(int **maze, int rows, int cols) {
  for (int r = 0; r < rows; r++) {
    free(maze[r]);
  }
  free(maze);
}