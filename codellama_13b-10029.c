//Code Llama-13B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: synchronous
/* A* Pathfinding Algorithm example program in a synchronous style */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 1000
#define INFINITY 9999999

typedef struct node {
  int x;
  int y;
  int g; // distance from start
  int h; // estimated distance to end
  int f; // g + h
  struct node *parent;
} node_t;

int map[MAX_NODES][MAX_NODES];
int start_x, start_y, end_x, end_y;
int visited[MAX_NODES][MAX_NODES];

void print_map() {
  for (int i = 0; i < MAX_NODES; i++) {
    for (int j = 0; j < MAX_NODES; j++) {
      printf("%3d", map[i][j]);
    }
    printf("\n");
  }
}

void initialize() {
  for (int i = 0; i < MAX_NODES; i++) {
    for (int j = 0; j < MAX_NODES; j++) {
      visited[i][j] = 0;
      map[i][j] = INFINITY;
    }
  }
}

void set_start_end(int sx, int sy, int ex, int ey) {
  start_x = sx;
  start_y = sy;
  end_x = ex;
  end_y = ey;
}

int get_neighbors(int x, int y, node_t **neighbors) {
  int count = 0;
  node_t *n = (node_t *)malloc(4 * sizeof(node_t));
  if (x > 0) {
    n[count].x = x - 1;
    n[count].y = y;
    n[count].parent = NULL;
    n[count].g = INFINITY;
    n[count].h = INFINITY;
    n[count].f = INFINITY;
    count++;
  }
  if (x < MAX_NODES - 1) {
    n[count].x = x + 1;
    n[count].y = y;
    n[count].parent = NULL;
    n[count].g = INFINITY;
    n[count].h = INFINITY;
    n[count].f = INFINITY;
    count++;
  }
  if (y > 0) {
    n[count].x = x;
    n[count].y = y - 1;
    n[count].parent = NULL;
    n[count].g = INFINITY;
    n[count].h = INFINITY;
    n[count].f = INFINITY;
    count++;
  }
  if (y < MAX_NODES - 1) {
    n[count].x = x;
    n[count].y = y + 1;
    n[count].parent = NULL;
    n[count].g = INFINITY;
    n[count].h = INFINITY;
    n[count].f = INFINITY;
    count++;
  }
  *neighbors = n;
  return count;
}

void a_star(int sx, int sy, int ex, int ey) {
  set_start_end(sx, sy, ex, ey);
  initialize();

  node_t *start = (node_t *)malloc(sizeof(node_t));
  start->x = sx;
  start->y = sy;
  start->parent = NULL;
  start->g = 0;
  start->h = abs(sx - ex) + abs(sy - ey);
  start->f = start->g + start->h;

  node_t *end = (node_t *)malloc(sizeof(node_t));
  end->x = ex;
  end->y = ey;
  end->parent = NULL;
  end->g = INFINITY;
  end->h = INFINITY;
  end->f = INFINITY;

  node_t *current = start;
  node_t *neighbors;
  int count;
  while (current != end) {
    count = get_neighbors(current->x, current->y, &neighbors);
    for (int i = 0; i < count; i++) {
      if (map[neighbors[i].x][neighbors[i].y] == INFINITY) {
        neighbors[i].g = current->g + 1;
        neighbors[i].h = abs(neighbors[i].x - end->x) + abs(neighbors[i].y - end->y);
        neighbors[i].f = neighbors[i].g + neighbors[i].h;
        neighbors[i].parent = current;
        map[neighbors[i].x][neighbors[i].y] = neighbors[i].f;
      }
    }
    free(neighbors);
    if (map[current->x][current->y] < map[end->x][end->y]) {
      end->x = current->x;
      end->y = current->y;
      end->parent = current->parent;
      end->g = current->g;
      end->h = current->h;
      end->f = current->f;
    }
    current = end;
  }

  // print the path
  printf("Path: \n");
  current = end;
  while (current->parent != NULL) {
    printf("(%d, %d) ", current->x, current->y);
    current = current->parent;
  }
  printf("\n");
}

int main() {
  print_map();
  a_star(0, 0, 9, 9);
  return 0;
}