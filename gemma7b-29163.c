//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: innovative
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

#define WALL_CHAR '#'
#define EMPTY_CHAR '.'

int main() {
  // Generate a random seed for the maze generator
  srand(time(NULL));

  // Create a 2D array to store the maze
  char **maze = (char**)malloc(MAZE_HEIGHT * sizeof(char*));
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    maze[i] = (char*)malloc(MAZE_WIDTH * sizeof(char));
  }

  // Generate the maze
  generate_maze(maze);

  // Print the maze
  print_maze(maze);

  // Free the memory allocated for the maze
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    free(maze[i]);
  }
  free(maze);

  return 0;
}

void generate_maze(char **maze) {
  // Set the walls of the maze
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (i == 0 || j == 0 || i == MAZE_HEIGHT - 1 || j == MAZE_WIDTH - 1) {
        maze[i][j] = WALL_CHAR;
      } else {
        maze[i][j] = EMPTY_CHAR;
      }
    }
  }

  // Dig the passages
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (maze[i][j] == EMPTY_CHAR) {
        int direction = rand() % 4;
        switch (direction) {
          case 0:
            maze[i - 1][j] = EMPTY_CHAR;
            break;
          case 1:
            maze[i][j + 1] = EMPTY_CHAR;
            break;
          case 2:
            maze[i + 1][j] = EMPTY_CHAR;
            break;
          case 3:
            maze[i][j - 1] = EMPTY_CHAR;
            break;
        }
      }
    }
  }
}

void print_maze(char **maze) {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c ", maze[i][j]);
    }
    printf("\n");
  }
}