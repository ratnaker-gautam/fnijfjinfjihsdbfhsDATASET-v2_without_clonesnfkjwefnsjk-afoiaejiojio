//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

void create_maze(int **maze, int n) {
  for (int i = 0; i < n; i++) {
    maze[i] = (int *)malloc(n * sizeof(int));
    for (int j = 0; j < n; j++) {
      maze[i][j] = 0;
    }
  }
}

void print_maze(int **maze, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int n = MAX;
  int **maze;
  create_maze(&maze, n);

  // Build the maze
  maze[2][2] = 1;
  maze[2][3] = 1;
  maze[3][2] = 1;
  maze[3][3] = 1;

  print_maze(maze, n);

  // Find the route
  int x = 0, y = 0, target_x = 4, target_y = 4;
  int direction = 0; // 0: up, 1: right, 2: down, 3: left

  while (x != target_x || y != target_y) {
    switch (direction) {
      case 0:
        maze[x][y] = 2;
        y--;
        break;
      case 1:
        maze[x][y] = 2;
        x++;
        break;
      case 2:
        maze[x][y] = 2;
        y++;
        break;
      case 3:
        maze[x][y] = 2;
        x--;
        break;
    }

    direction = (direction + 1) % 4;
  }

  print_maze(maze, n);

  return 0;
}