//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int cx,cy;

char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
  {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
  {'#', ' ', '#', ' ', '#', '#', ' ', '#', ' ', '#'},
  {'#', ' ', '#', ' ', '#', '#', ' ', '#', ' ', '#'},
  {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};


bool is_valid_move(int x, int y) {
  return (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == ' ');
}

bool find_path(int x, int y) {
  if (x == MAZE_WIDTH - 1 && y == MAZE_HEIGHT - 1) {
    return true;
  }

  if (is_valid_move(x, y)) {
    maze[y][x] = '+';
    if (find_path(x + 1, y) || find_path(x - 1, y) || find_path(x, y + 1) || find_path(x, y - 1)) {
      return true;
    }
    maze[y][x] = ' ';
  }

  return false;
}

int main() {
  cx = 1;
  cy = 1;

  if (find_path(cx, cy)) {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
      for (int j = 0; j < MAZE_WIDTH; j++) {
        printf("%c", maze[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("No path found.\n");
  }

  return 0;
}