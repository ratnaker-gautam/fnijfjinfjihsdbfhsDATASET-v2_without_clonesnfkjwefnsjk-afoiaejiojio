//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define MAZE_SIZE 10
#define MAZE_WALL '#'
#define MAZE_SPACE ' '
#define MAZE_START 'S'
#define MAZE_END 'E'

typedef struct {
  int x;
  int y;
} point_t;

typedef struct {
  point_t start;
  point_t end;
  char maze[MAZE_SIZE][MAZE_SIZE];
} maze_t;

bool is_valid_move(maze_t *maze, point_t point) {
  return point.x >= 0 && point.x < MAZE_SIZE &&
         point.y >= 0 && point.y < MAZE_SIZE &&
         maze->maze[point.x][point.y] != MAZE_WALL;
}

bool find_path(maze_t *maze, point_t current, point_t *path, int path_length) {
  if (current.x == maze->end.x && current.y == maze->end.y) {
    return true;
  }

  maze->maze[current.x][current.y] = MAZE_WALL;

  point_t adjacent_points[] = {
    {current.x - 1, current.y},
    {current.x + 1, current.y},
    {current.x, current.y - 1},
    {current.x, current.y + 1}
  };

  for (int i = 0; i < 4; i++) {
    point_t adjacent_point = adjacent_points[i];
    if (is_valid_move(maze, adjacent_point)) {
      path[path_length] = adjacent_point;
      if (find_path(maze, adjacent_point, path, path_length + 1)) {
        return true;
      }
    }
  }

  maze->maze[current.x][current.y] = MAZE_SPACE;
  return false;
}

void print_maze(maze_t *maze) {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%c", maze->maze[i][j]);
    }
    printf("\n");
  }
}

void print_path(point_t *path, int path_length) {
  printf("Path: ");
  for (int i = 0; i < path_length; i++) {
    printf("(%d, %d) ", path[i].x, path[i].y);
  }
  printf("\n");
}

int main() {
  maze_t maze = {
    .start = {0, 0},
    .end = {9, 9},
    .maze = {
      {MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_SPACE, MAZE_WALL, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_WALL, MAZE_SPACE, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_WALL, MAZE_SPACE, MAZE_SPACE, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_SPACE, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_SPACE, MAZE_WALL},
      {MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL, MAZE_WALL}
    }
  };

  point_t path[MAZE_SIZE * MAZE_SIZE];
  int path_length = 0;

  if (find_path(&maze, maze.start, path, path_length)) {
    print_maze(&maze);
    print_path(path, path_length);
  } else {
    printf("No path found.\n");
  }

  return 0;
}