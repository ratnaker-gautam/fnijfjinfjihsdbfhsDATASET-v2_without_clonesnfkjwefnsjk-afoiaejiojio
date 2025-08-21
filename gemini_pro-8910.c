//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

int maze[MAZE_SIZE][MAZE_SIZE] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

int visited[MAZE_SIZE][MAZE_SIZE];

int find_path(int x, int y) {
  if (x == END_X && y == END_Y) {
    return 1;
  }

  if (maze[x][y] == 1 || visited[x][y] == 1) {
    return 0;
  }

  visited[x][y] = 1;

  if (find_path(x + 1, y) || find_path(x, y + 1) || find_path(x - 1, y) || find_path(x, y - 1)) {
    return 1;
  }

  visited[x][y] = 0;

  return 0;
}

int main() {
  if (find_path(START_X, START_Y)) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}