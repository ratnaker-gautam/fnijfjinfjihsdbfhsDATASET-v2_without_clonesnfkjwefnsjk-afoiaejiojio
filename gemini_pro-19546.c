//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[WIDTH][HEIGHT];

void generateMaze() {
  srand(time(NULL));

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = 0;
    }
  }

  for (int i = 1; i < WIDTH - 1; i++) {
    for (int j = 1; j < HEIGHT - 1; j++) {
      if (rand() % 2 == 0) {
        maze[i][j] |= 1;
      } else {
        maze[i][j] |= 2;
      }
    }
  }

  for (int i = 0; i < WIDTH; i++) {
    maze[i][0] = 1;
    maze[i][HEIGHT - 1] = 1;
  }

  for (int j = 0; j < HEIGHT; j++) {
    maze[0][j] = 2;
    maze[WIDTH - 1][j] = 2;
  }
}

void printMaze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze[i][j] & 1) {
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