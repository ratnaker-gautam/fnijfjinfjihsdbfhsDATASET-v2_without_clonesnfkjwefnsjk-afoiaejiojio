//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

int maze[MAZE_HEIGHT][MAZE_WIDTH];

void generate_maze() {
  int x, y;
  for (x = 0; x < MAZE_HEIGHT; x++) {
    for (y = 0; y < MAZE_WIDTH; y++) {
      maze[x][y] = 1;
    }
  }

  int stack[MAZE_HEIGHT * MAZE_WIDTH];
  int top = 0;

  x = 0;
  y = 0;

  while (top > 0 || !maze[x][y]) {
    if (maze[x][y] == 0) {
      stack[top++] = x;
      stack[top++] = y;
      maze[x][y] = 1;
    }

    int directions[4] = {0, 1, 2, 3};

    for (int i = 0; i < 4; i++) {
      int j = rand() % 4;
      int temp = directions[i];
      directions[i] = directions[j];
      directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
      int dx = 0;
      int dy = 0;

      switch (directions[i]) {
        case 0:
          dx = -1;
          break;
        case 1:
          dy = -1;
          break;
        case 2:
          dx = 1;
          break;
        case 3:
          dy = 1;
          break;
      }

      if (x + dx >= 0 && x + dx < MAZE_HEIGHT && y + dy >= 0 && y + dy < MAZE_WIDTH && maze[x + dx][y + dy] == 0) {
        x += dx;
        y += dy;
        break;
      }
    }

    if (x == 0 && y == 0) {
      top--;
    } else {
      x = stack[--top];
      y = stack[--top];
    }
  }
}

void print_maze() {
  for (int x = 0; x < MAZE_HEIGHT; x++) {
    for (int y = 0; y < MAZE_WIDTH; y++) {
      if (maze[x][y] == 0) {
        printf(" ");
      } else {
        printf("#");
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