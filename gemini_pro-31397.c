//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10

int maze[MAZE_SIZE][MAZE_SIZE];
int visited[MAZE_SIZE][MAZE_SIZE];
int path[MAZE_SIZE][MAZE_SIZE];

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(int x, int y) {
  return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && !visited[x][y] && maze[x][y] != 1;
}

int find_path(int x, int y, int **path) {
  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }

  visited[x][y] = 1;
  path[x][y] = 1;

  if (is_valid_move(x + 1, y)) {
    if (find_path(x + 1, y, path)) {
      return 1;
    }
  }

  if (is_valid_move(x, y + 1)) {
    if (find_path(x, y + 1, path)) {
      return 1;
    }
  }

  if (is_valid_move(x - 1, y)) {
    if (find_path(x - 1, y, path)) {
      return 1;
    }
  }

  if (is_valid_move(x, y - 1)) {
    if (find_path(x, y - 1, path)) {
      return 1;
    }
  }

  visited[x][y] = 0;
  path[x][y] = 0;
  return 0;
}

int main() {
  // Initialize the maze
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = 0;
    }
  }

  // Set obstacles
  maze[2][2] = 1;
  maze[2][3] = 1;
  maze[2][4] = 1;
  maze[3][2] = 1;
  maze[4][2] = 1;

  // Print the maze
  print_maze();

  // Find the path
  int **path = malloc(sizeof(int *) * MAZE_SIZE);
  for (int i = 0; i < MAZE_SIZE; i++) {
    path[i] = malloc(sizeof(int) * MAZE_SIZE);
  }

  if (find_path(0, 0, path)) {
    printf("Path found:\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
      for (int j = 0; j < MAZE_SIZE; j++) {
        printf("%d ", path[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("No path found.\n");
  }

  for (int i = 0; i < MAZE_SIZE; i++) {
    free(path[i]);
  }
  free(path);

  return 0;
}