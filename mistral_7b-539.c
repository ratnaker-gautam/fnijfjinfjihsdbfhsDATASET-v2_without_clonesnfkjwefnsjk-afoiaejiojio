//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: recursive
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10

char maze[HEIGHT][WIDTH];

bool isValidMove(int x, int y) {
  return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] != '#');
}

bool findPath(int x, int y, int *path, int pathSize, int *pathIndex) {
  if (x == WIDTH - 1 && y == HEIGHT - 1) {
    path[*pathIndex] = x * HEIGHT + y;
    (*pathIndex)++;
    return true;
  }

  if (isValidMove(x + 2, y)) {
    maze[y][x + 1] = '.' ; // mark the current cell as visited
    if (findPath(x + 2, y, path, pathSize, pathIndex)) {
      path[*pathIndex] = x * HEIGHT + y;
      (*pathIndex)++;
      return true;
    }
    maze[y][x + 1] = maze[y][x]; // backtrack
  }

  if (isValidMove(x - 2, y)) {
    maze[y][x + 1] = '.' ; // mark the current cell as visited
    if (findPath(x - 2, y, path, pathSize, pathIndex)) {
      path[*pathIndex] = x * HEIGHT + y;
      (*pathIndex)++;
      return true;
    }
    maze[y][x + 1] = maze[y][x]; // backtrack
  }

  if (isValidMove(x, y + 2)) {
    maze[y][x + 1] = '.' ; // mark the current cell as visited
    if (findPath(x, y + 2, path, pathSize, pathIndex)) {
      path[*pathIndex] = x * HEIGHT + y;
      (*pathIndex)++;
      return true;
    }
    maze[y][x + 1] = maze[y][x]; // backtrack
  }

  if (isValidMove(x, y - 2)) {
    maze[y][x + 1] = '.' ; // mark the current cell as visited
    if (findPath(x, y - 2, path, pathSize, pathIndex)) {
      path[*pathIndex] = x * HEIGHT + y;
      (*pathIndex)++;
      return true;
    }
    maze[y][x + 1] = maze[y][x]; // backtrack
  }

  return false;
}

int main() {
  int x = 0, y = 0;
  int path[WIDTH * HEIGHT], pathSize = WIDTH * HEIGHT, pathIndex = 0;
  maze[HEIGHT - 1][WIDTH - 1] = 'E';
  maze[0][0] = 'S';

  // maze definition
  // ...

  findPath(x, y, path, pathSize, &pathIndex);

  printf("Path found:");
  for (int i = 0; i < pathIndex; i++) {
    printf(" (%d, %d)", path[i] / HEIGHT, path[i] % HEIGHT);
  }
  printf("\n");

  return 0;
}