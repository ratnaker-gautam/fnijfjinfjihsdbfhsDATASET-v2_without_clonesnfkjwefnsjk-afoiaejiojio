//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: shape shifting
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

int visited[MAZE_HEIGHT][MAZE_WIDTH];

int stack[MAZE_HEIGHT * MAZE_WIDTH];
int stack_top = 0;

int start_x = 1;
int start_y = 1;

int end_x = 8;
int end_y = 8;

int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};

void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (visited[i][j]) {
        printf(" ");
      } else {
        printf("%d", maze[i][j]);
      }
    }
    printf("\n");
  }
}

int is_valid_move(int x, int y) {
  return x >= 0 && x < MAZE_HEIGHT && y >= 0 && y < MAZE_WIDTH && maze[x][y] == 0 && !visited[x][y];
}

void push_to_stack(int x, int y) {
  stack[stack_top++] = x;
  stack[stack_top++] = y;
}

int pop_from_stack(int *x, int *y) {
  if (stack_top > 0) {
    *y = stack[--stack_top];
    *x = stack[--stack_top];
    return 1;
  }
  return 0;
}

int find_path() {
  push_to_stack(start_x, start_y);

  while (stack_top > 0) {
    int x, y;
    if (!pop_from_stack(&x, &y)) {
      return 0;
    }

    if (x == end_x && y == end_y) {
      return 1;
    }

    visited[x][y] = 1;

    for (int i = 0; i < 4; i++) {
      int new_x = x + dx[i];
      int new_y = y + dy[i];

      if (is_valid_move(new_x, new_y)) {
        push_to_stack(new_x, new_y);
      }
    }
  }

  return 0;
}

int main() {
  if (find_path()) {
    printf("Path found!\n");
    print_maze();
  } else {
    printf("No path found.\n");
  }

  return 0;
}