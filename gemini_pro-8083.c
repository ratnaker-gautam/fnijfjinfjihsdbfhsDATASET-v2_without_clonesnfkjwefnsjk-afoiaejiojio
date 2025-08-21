//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

int maze[HEIGHT][WIDTH];

void generate_maze() {
  int i, j;

  // Initialize the maze to all walls
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create the entrance of the maze
  maze[0][0] = 0;

  // Create the exit of the maze
  maze[HEIGHT - 1][WIDTH - 1] = 0;

  // Generate the rest of the maze
  for (i = 1; i < HEIGHT - 1; i++) {
    for (j = 1; j < WIDTH - 1; j++) {
      if (rand() % 2 == 0) {
        maze[i][j] = 0;
      }
    }
  }
}

void print_maze() {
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
  srand(time(NULL));

  generate_maze();
  print_maze();

  return 0;
}