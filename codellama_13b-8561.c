//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_STEPS 100

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point start;
  Point end;
} Maze;

void print_maze(Maze maze) {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      if (i == maze.start.x && j == maze.start.y) {
        printf("S");
      } else if (i == maze.end.x && j == maze.end.y) {
        printf("E");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void print_path(Point path[], int steps) {
  for (int i = 0; i < steps; i++) {
    printf("(%d, %d) -> ", path[i].x, path[i].y);
  }
  printf("\n");
}

void find_path(Maze maze, Point path[], int steps) {
  if (steps > MAX_STEPS) {
    printf("Max steps reached.\n");
    return;
  }

  if (maze.start.x == maze.end.x && maze.start.y == maze.end.y) {
    print_path(path, steps);
    return;
  }

  Point new_path[steps + 1];
  for (int i = 0; i < steps; i++) {
    new_path[i] = path[i];
  }

  // Check all possible moves
  if (maze.start.x > 0) {
    new_path[steps].x = maze.start.x - 1;
    new_path[steps].y = maze.start.y;
    find_path(maze, new_path, steps + 1);
  }
  if (maze.start.x < MAP_WIDTH - 1) {
    new_path[steps].x = maze.start.x + 1;
    new_path[steps].y = maze.start.y;
    find_path(maze, new_path, steps + 1);
  }
  if (maze.start.y > 0) {
    new_path[steps].x = maze.start.x;
    new_path[steps].y = maze.start.y - 1;
    find_path(maze, new_path, steps + 1);
  }
  if (maze.start.y < MAP_HEIGHT - 1) {
    new_path[steps].x = maze.start.x;
    new_path[steps].y = maze.start.y + 1;
    find_path(maze, new_path, steps + 1);
  }
}

int main() {
  Maze maze;
  maze.start.x = rand() % MAP_WIDTH;
  maze.start.y = rand() % MAP_HEIGHT;
  maze.end.x = rand() % MAP_WIDTH;
  maze.end.y = rand() % MAP_HEIGHT;

  Point path[MAX_STEPS];
  path[0] = maze.start;

  find_path(maze, path, 1);

  return 0;
}