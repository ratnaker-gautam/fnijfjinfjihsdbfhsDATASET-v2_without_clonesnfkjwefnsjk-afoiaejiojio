//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

enum {
  WALL = '#',
  FLOOR = ' ',
  START = 'S',
  END = 'E',
};

int maze[MAZE_HEIGHT][MAZE_WIDTH];

void generate_maze() {
  srand(time(NULL));

  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = WALL;
    }
  }

  int x = 0;
  int y = 0;

  while (x != MAZE_WIDTH - 1 || y != MAZE_HEIGHT - 1) {
    int directions[4] = {0, 1, 2, 3};

    for (int i = 0; i < 4; i++) {
      int index = rand() % 4;
      int temp = directions[index];
      directions[index] = directions[i];
      directions[i] = temp;
    }

    for (int i = 0; i < 4; i++) {
      int dx = 0;
      int dy = 0;

      switch (directions[i]) {
        case 0:
          dx = 1;
          break;
        case 1:
          dy = 1;
          break;
        case 2:
          dx = -1;
          break;
        case 3:
          dy = -1;
          break;
      }

      if (x + dx >= 0 && x + dx < MAZE_WIDTH && y + dy >= 0 && y + dy < MAZE_HEIGHT && maze[y + dy][x + dx] == WALL) {
        maze[y][x] = FLOOR;
        maze[y + dy][x + dx] = FLOOR;
        x += dx;
        y += dy;
        break;
      }
    }
  }

  maze[0][0] = START;
  maze[MAZE_HEIGHT - 1][MAZE_WIDTH - 1] = END;
}

void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  generate_maze();
  print_maze();

  return 0;
}