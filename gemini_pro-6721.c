//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[HEIGHT][WIDTH];

void generateMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  srand(time(NULL));

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (rand() % 2 == 0) {
        maze[i][j] = 0;
      }
    }
  }

  for (int i = 0; i < HEIGHT; i++) {
    maze[i][0] = 0;
    maze[i][WIDTH - 1] = 0;
  }

  for (int j = 0; j < WIDTH; j++) {
    maze[0][j] = 0;
    maze[HEIGHT - 1][j] = 0;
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
  generateMaze();
  printMaze();
  return 0;
}