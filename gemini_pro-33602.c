//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH  20
#define MAZE_HEIGHT 20

int maze[MAZE_HEIGHT][MAZE_WIDTH];

void generate_maze() {
  int i, j;

  // Initialize the maze to all walls.
  for (i = 0; i < MAZE_HEIGHT; i++) {
    for (j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create the entrance and exit.
  maze[0][0] = 0;
  maze[MAZE_HEIGHT - 1][MAZE_WIDTH - 1] = 0;

  // Create the maze.
  for (i = 1; i < MAZE_HEIGHT - 1; i++) {
    for (j = 1; j < MAZE_WIDTH - 1; j++) {
      if (rand() % 2 == 0) {
        maze[i][j] = 0;
      }
    }
  }

  // Fix the maze.
  for (i = 1; i < MAZE_HEIGHT - 1; i++) {
    for (j = 1; j < MAZE_WIDTH - 1; j++) {
      if (maze[i][j] == 0 && maze[i - 1][j] == 0 && maze[i + 1][j] == 0 && maze[i][j - 1] == 0 && maze[i][j + 1] == 0) {
        maze[i][j] = 1;
      }
    }
  }
}

void print_maze() {
  int i, j;

  for (i = 0; i < MAZE_HEIGHT; i++) {
    for (j = 0; j < MAZE_WIDTH; j++) {
      if (maze[i][j] == 0) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Generate the maze.
  generate_maze();

  // Print the maze.
  print_maze();

  return 0;
}