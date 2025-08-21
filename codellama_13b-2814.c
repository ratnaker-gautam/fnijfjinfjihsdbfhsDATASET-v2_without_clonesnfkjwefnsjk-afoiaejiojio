//Code Llama-13B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

typedef struct {
  int x;
  int y;
} point;

void a_star(int grid[N][N], point start, point goal) {
  int closed[N][N];
  int open[N][N];
  int path[N][N];
  int cost[N][N];

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      closed[i][j] = 0;
      open[i][j] = 0;
      path[i][j] = 0;
      cost[i][j] = 0;
    }
  }

  closed[start.x][start.y] = 1;
  open[start.x][start.y] = 1;
  cost[start.x][start.y] = 0;

  while (open[goal.x][goal.y] == 0) {
    int current_x = -1;
    int current_y = -1;
    int current_cost = -1;

    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        if (open[i][j] == 1 && cost[i][j] < current_cost) {
          current_x = i;
          current_y = j;
          current_cost = cost[i][j];
        }
      }
    }

    closed[current_x][current_y] = 1;
    open[current_x][current_y] = 0;

    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        if (closed[i][j] == 0 && grid[i][j] == 1) {
          int new_cost = cost[current_x][current_y] + 1;
          if (new_cost < cost[i][j]) {
            cost[i][j] = new_cost;
            path[i][j] = current_x * N + current_y;
            open[i][j] = 1;
          }
        }
      }
    }
  }

  int x = goal.x;
  int y = goal.y;

  while (x != start.x || y != start.y) {
    x = path[x][y] / N;
    y = path[x][y] % N;
    printf("%d %d\n", x, y);
  }
}

int main() {
  int grid[N][N] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 1, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 1, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 1, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 1, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  };

  point start = {5, 5};
  point goal = {2, 2};

  a_star(grid, start, goal);

  return 0;
}