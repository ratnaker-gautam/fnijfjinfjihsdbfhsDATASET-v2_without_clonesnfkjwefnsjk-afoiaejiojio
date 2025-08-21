//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generate_maze() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  srand(time(NULL));
  for (i = 1; i < HEIGHT - 1; i++) {
    for (j = 1; j < WIDTH - 1; j++) {
      if (i % 2 == 1 && j % 2 == 1) {
        int a = rand() % 4;
        switch (a) {
          case 0:
            maze[i][j] = 0;
            break;
          case 1:
            maze[i][j + 1] = 0;
            break;
          case 2:
            maze[i + 1][j] = 0;
            break;
          case 3:
            maze[i][j - 1] = 0;
            break;
        }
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
  generate_maze();
  print_maze();
  return 0;
}