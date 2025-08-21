//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10
#define PATH_SIZE 100

int maze[MAZE_SIZE][MAZE_SIZE];
int path[PATH_SIZE];
int path_length;

int is_valid_move(int x, int y) {
  return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] != 1);
}

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

void print_path() {
  for (int i = 0; i < path_length; i++) {
    printf("%d ", path[i]);
  }
  printf("\n");
}

int find_path(int x, int y) {
  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }

  if (is_valid_move(x, y)) {
    path[path_length++] = x * MAZE_SIZE + y;
    if (find_path(x + 1, y) || find_path(x, y + 1)) {
      return 1;
    }
    path_length--;
  }

  return 0;
}

int main() {
  memset(maze, 0, sizeof(maze));

  // Set up the maze
  maze[0][1] = 1;
  maze[1][2] = 1;
  maze[2][3] = 1;
  maze[3][4] = 1;
  maze[4][5] = 1;

  // Print the maze
  print_maze();

  // Find the path
  if (find_path(0, 0)) {
    // Print the path
    print_path();
  } else {
    printf("No path found\n");
  }

  return 0;
}