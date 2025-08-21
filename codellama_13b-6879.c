//Code Llama-13B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 100

struct Node {
  int x;
  int y;
  int g;
  int h;
  int f;
  int p;
  struct Node *prev;
};

int is_valid(int x, int y, int grid[N][N]) {
  return x >= 0 && x < N && y >= 0 && y < N && grid[x][y] != 1;
}

void a_star(int start_x, int start_y, int goal_x, int goal_y, int grid[N][N], struct Node *path) {
  struct Node current, next;
  int i, j, k;

  current.x = start_x;
  current.y = start_y;
  current.g = 0;
  current.h = abs(goal_x - start_x) + abs(goal_y - start_y);
  current.f = current.g + current.h;
  current.p = -1;
  current.prev = NULL;

  while (current.x != goal_x || current.y != goal_y) {
    for (i = -1; i <= 1; i++) {
      for (j = -1; j <= 1; j++) {
        next.x = current.x + i;
        next.y = current.y + j;
        if (is_valid(next.x, next.y, grid)) {
          next.g = current.g + 1;
          next.h = abs(goal_x - next.x) + abs(goal_y - next.y);
          next.f = next.g + next.h;
          next.p = current.p;
          next.prev = &current;
          if (next.f < current.f) {
            current = next;
          }
        }
      }
    }
  }

  k = 0;
  while (current.prev != NULL) {
    path[k] = current;
    current = *current.prev;
    k++;
  }
  path[k] = current;
}

int main() {
  int grid[N][N] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };
  struct Node path[N];
  int start_x = 1;
  int start_y = 1;
  int goal_x = 8;
  int goal_y = 8;

  a_star(start_x, start_y, goal_x, goal_y, grid, path);

  for (int i = 0; i < N; i++) {
    printf("%d %d\n", path[i].x, path[i].y);
  }

  return 0;
}