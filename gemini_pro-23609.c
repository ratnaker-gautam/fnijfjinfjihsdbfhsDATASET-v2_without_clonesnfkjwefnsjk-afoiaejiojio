//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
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

typedef struct {
  int x;
  int y;
} point;

point stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

void push(point p) {
  stack[stack_top++] = p;
}

point pop() {
  return stack[--stack_top];
}

int is_valid(point p) {
  return p.x >= 0 && p.x < MAZE_WIDTH && p.y >= 0 && p.y < MAZE_HEIGHT && maze[p.y][p.x] == 0;
}

int is_goal(point p) {
  return p.x == MAZE_WIDTH - 1 && p.y == MAZE_HEIGHT - 1;
}

void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  point start = {0, 0};
  push(start);

  while (stack_top > 0) {
    point p = pop();

    if (is_goal(p)) {
      printf("Found a route to the goal!\n");
      print_maze();
      return 0;
    }

    point neighbors[4] = {{p.x - 1, p.y}, {p.x + 1, p.y}, {p.x, p.y - 1}, {p.x, p.y + 1}};
    for (int i = 0; i < 4; i++) {
      if (is_valid(neighbors[i])) {
        push(neighbors[i]);
        maze[neighbors[i].y][neighbors[i].x] = 2;  // Mark as visited
      }
    }
  }

  printf("No route to the goal found.\n");
  print_maze();
  return 0;
}