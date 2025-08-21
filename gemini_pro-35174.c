//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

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

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int find_path(int x, int y) {
  if (x < 0 || x >= MAZE_SIZE) {
    return 0;
  }
  if (y < 0 || y >= MAZE_SIZE) {
    return 0;
  }

  if (maze[x][y] == 1) {
    return 0;
  }
  if (visited[x][y] == 1) {
    return 0;
  }

  visited[x][y] = 1;

  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }

  return find_path(x + 1, y) || find_path(x - 1, y) || find_path(x, y + 1) || find_path(x, y - 1);
}

int main(void) {
  if (find_path(1, 1) == 1) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}