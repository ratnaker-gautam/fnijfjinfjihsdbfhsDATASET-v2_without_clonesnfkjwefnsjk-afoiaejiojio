//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GRID_SIZE 100
#define MAX_PATH_LENGTH 100

typedef struct {
  int x;
  int y;
} point;

typedef struct {
  point grid[MAX_GRID_SIZE][MAX_GRID_SIZE];
  int grid_size;
  point start;
  point end;
} grid;

typedef struct {
  point path[MAX_PATH_LENGTH];
  int path_length;
} path;

grid create_grid(int grid_size) {
  grid g;
  g.grid_size = grid_size;
  for (int i = 0; i < grid_size; i++) {
    for (int j = 0; j < grid_size; j++) {
      g.grid[i][j].x = i;
      g.grid[i][j].y = j;
    }
  }
  return g;
}

path find_path(grid g, point start, point end) {
  path p;
  p.path_length = 0;
  p.path[p.path_length++] = start;
  while (p.path_length > 0) {
    point current = p.path[p.path_length - 1];
    if (current.x == end.x && current.y == end.y) {
      return p;
    }
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        if (i == 0 && j == 0) {
          continue;
        }
        point next = {current.x + i, current.y + j};
        if (next.x < 0 || next.x >= g.grid_size || next.y < 0 || next.y >= g.grid_size) {
          continue;
        }
        if (g.grid[next.x][next.y].x == -1 || g.grid[next.x][next.y].y == -1) {
          continue;
        }
        int found = 0;
        for (int k = 0; k < p.path_length; k++) {
          if (p.path[k].x == next.x && p.path[k].y == next.y) {
            found = 1;
            break;
          }
        }
        if (!found) {
          p.path[p.path_length++] = next;
        }
      }
    }
    p.path_length--;
  }
  return p;
}

void print_path(path p) {
  for (int i = 0; i < p.path_length; i++) {
    printf("(%d, %d)\n", p.path[i].x, p.path[i].y);
  }
}

int main() {
  grid g = create_grid(10);
  g.start.x = 0;
  g.start.y = 0;
  g.end.x = 9;
  g.end.y = 9;
  path p = find_path(g, g.start, g.end);
  print_path(p);
  return 0;
}