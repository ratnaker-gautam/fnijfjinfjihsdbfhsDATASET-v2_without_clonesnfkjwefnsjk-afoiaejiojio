//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  Position start;
  Position end;
} Path;

typedef struct {
  Position position;
  int cost;
  int visited;
} Node;

void create_path(Path *path, Position start, Position end) {
  path->start = start;
  path->end = end;
}

void create_node(Node *node, Position position, int cost, int visited) {
  node->position = position;
  node->cost = cost;
  node->visited = visited;
}

void print_path(Path *path) {
  Position current = path->start;
  while (current.x != path->end.x || current.y != path->end.y) {
    printf("(%d, %d)\n", current.x, current.y);
    current.x++;
    current.y++;
  }
}

int main() {
  Position start = {0, 0};
  Position end = {MAP_WIDTH - 1, MAP_HEIGHT - 1};
  Path path;
  create_path(&path, start, end);

  Node nodes[MAP_WIDTH * MAP_HEIGHT];
  for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
    create_node(&nodes[i], (Position){i % MAP_WIDTH, i / MAP_WIDTH}, 1, 0);
  }

  int current_node = 0;
  while (nodes[current_node].visited == 0) {
    if (nodes[current_node].position.x == path.end.x && nodes[current_node].position.y == path.end.y) {
      print_path(&path);
      return 0;
    }
    nodes[current_node].visited = 1;
    current_node = (current_node + 1) % (MAP_WIDTH * MAP_HEIGHT);
  }

  return 1;
}