//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MAZE_WIDTH 100
#define MAX_MAZE_HEIGHT 100

typedef struct {
  int x;
  int y;
  int direction; // 0 = up, 1 = right, 2 = down, 3 = left
} Path;

typedef struct {
  int width;
  int height;
  char maze[MAX_MAZE_WIDTH][MAX_MAZE_HEIGHT];
  Path path[MAX_MAZE_WIDTH * MAX_MAZE_HEIGHT];
  int path_length;
} Maze;

Maze maze;

void init_maze(Maze *maze, int width, int height) {
  maze->width = width;
  maze->height = height;
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      maze->maze[i][j] = '#';
    }
  }
}

void print_maze(Maze *maze) {
  for (int i = 0; i < maze->width; i++) {
    for (int j = 0; j < maze->height; j++) {
      printf("%c", maze->maze[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(Maze *maze, Path *path) {
  if (path->x < 0 || path->x >= maze->width || path->y < 0 || path->y >= maze->height) {
    return 0;
  }
  if (maze->maze[path->x][path->y] == '#') {
    return 0;
  }
  return 1;
}

int find_path(Maze *maze) {
  maze->path_length = 0;
  Path path;
  path.x = 0;
  path.y = 0;
  path.direction = 0;
  while (1) {
    if (!is_valid_move(maze, &path)) {
      if (path.direction == 3) {
        path.direction = 0;
        path.x--;
      } else {
        path.direction++;
      }
    } else {
      maze->path[maze->path_length++] = path;
      switch (path.direction) {
        case 0:
          path.y--;
          break;
        case 1:
          path.x++;
          break;
        case 2:
          path.y++;
          break;
        case 3:
          path.x--;
          break;
      }
    }
    if (path.x == maze->width - 1 && path.y == maze->height - 1) {
      return 1;
    }
  }
  return 0;
}

int main() {
  init_maze(&maze, 10, 10);
  maze.maze[0][0] = 'S';
  maze.maze[9][9] = 'E';
  if (find_path(&maze)) {
    printf("Found path:\n");
    for (int i = 0; i < maze.path_length; i++) {
      printf("(%d, %d)\n", maze.path[i].x, maze.path[i].y);
    }
  } else {
    printf("No path found.\n");
  }
  return 0;
}