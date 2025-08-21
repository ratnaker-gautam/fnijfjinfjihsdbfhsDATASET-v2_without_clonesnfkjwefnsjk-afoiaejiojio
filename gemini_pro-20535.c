//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
  int x, y;
} point;

typedef struct node {
  point pos;
  int g, h, f;
  struct node *parent;
} node;

int map[MAX_SIZE][MAX_SIZE];
node queue[MAX_SIZE * MAX_SIZE];
int queue_size;

int dx[] = { -1, 0, 1, 0 };
int dy[] = { 0, 1, 0, -1 };

int heuristic(point a, point b) {
  return abs(a.x - b.x) + abs(a.y - b.y);
}

int compare(const void *a, const void *b) {
  node *n1 = (node *)a;
  node *n2 = (node *)b;
  return n1->f - n2->f;
}

int enqueue(node *n) {
  if (queue_size == MAX_SIZE * MAX_SIZE) return 0;
  queue[queue_size++] = *n;
  qsort(queue, queue_size, sizeof(node), compare);
  return 1;
}

node *dequeue() {
  if (queue_size == 0) return NULL;
  return &queue[--queue_size];
}

int is_valid(point p) {
  return p.x >= 0 && p.x < MAX_SIZE && p.y >= 0 && p.y < MAX_SIZE && map[p.x][p.y] != 1;
}

node *a_star(point start, point end) {
  node *current = malloc(sizeof(node));
  *current = (node){ start, 0, heuristic(start, end), heuristic(start, end), NULL };
  
  while (current->pos.x != end.x || current->pos.y != end.y) {
    for (int i = 0; i < 4; i++) {
      point next = { current->pos.x + dx[i], current->pos.y + dy[i] };
      if (is_valid(next)) {
        node *n = malloc(sizeof(node));
        *n = (node){ next, current->g + 1, heuristic(next, end), current->g + 1 + heuristic(next, end), current };
        if (enqueue(n)) current = n;
        else free(n);
      }
    }
    current = dequeue();
    if (current == NULL) return NULL;
  }
  
  return current;
}

void print_path(node *n) {
  if (n->parent == NULL) return;
  print_path(n->parent);
  printf("(%d, %d)\n", n->pos.x, n->pos.y);
}

int main() {
  point start = { 0, 0 };
  point end = { 9, 9 };
  
  // Generate a random map
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      map[i][j] = rand() % 10;
    }
  }
  
  node *path = a_star(start, end);
  if (path == NULL) printf("No path found\n");
  else print_path(path);
  
  return 0;
}