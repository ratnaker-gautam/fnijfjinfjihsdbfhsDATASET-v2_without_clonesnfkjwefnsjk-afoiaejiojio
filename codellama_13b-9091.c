//Code Llama-13B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point start;
  Point end;
} Edge;

typedef struct {
  Point node;
  int g;
  int h;
  int f;
} Node;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void init_nodes(Node* nodes) {
  for (int i = 0; i < MAX_NODES; i++) {
    nodes[i].g = 0;
    nodes[i].h = 0;
    nodes[i].f = 0;
  }
}

void init_edges(Edge* edges) {
  for (int i = 0; i < MAX_EDGES; i++) {
    edges[i].start = (Point) { 0, 0 };
    edges[i].end = (Point) { 0, 0 };
  }
}

void add_node(Node* nodes, int x, int y) {
  nodes[num_nodes].node = (Point) { x, y };
  num_nodes++;
}

void add_edge(Edge* edges, int start_x, int start_y, int end_x, int end_y) {
  edges[num_edges].start = (Point) { start_x, start_y };
  edges[num_edges].end = (Point) { end_x, end_y };
  num_edges++;
}

void set_g_value(Node* nodes, int index, int value) {
  nodes[index].g = value;
}

void set_h_value(Node* nodes, int index, int value) {
  nodes[index].h = value;
}

void set_f_value(Node* nodes, int index) {
  nodes[index].f = nodes[index].g + nodes[index].h;
}

int get_min_f_value(Node* nodes) {
  int min_f = nodes[0].f;
  int min_index = 0;
  for (int i = 1; i < num_nodes; i++) {
    if (nodes[i].f < min_f) {
      min_f = nodes[i].f;
      min_index = i;
    }
  }
  return min_index;
}

int get_parent(Node* nodes, int index) {
  for (int i = 0; i < num_edges; i++) {
    if (edges[i].end.x == nodes[index].node.x && edges[i].end.y == nodes[index].node.y) {
      return edges[i].start.x;
    }
  }
  return -1;
}

void print_path(Node* nodes, int index) {
  int parent = get_parent(nodes, index);
  if (parent == -1) {
    printf("Path: ");
  } else {
    print_path(nodes, parent);
  }
  printf("%d ", nodes[index].node.x);
  printf("%d\n", nodes[index].node.y);
}

void a_star(Node* nodes, Edge* edges, int start_x, int start_y, int end_x, int end_y) {
  init_nodes(nodes);
  init_edges(edges);
  add_node(nodes, start_x, start_y);
  add_edge(edges, start_x, start_y, end_x, end_y);

  int min_index = get_min_f_value(nodes);
  while (min_index != -1) {
    if (nodes[min_index].node.x == end_x && nodes[min_index].node.y == end_y) {
      print_path(nodes, min_index);
      return;
    }

    for (int i = 0; i < num_edges; i++) {
      if (edges[i].start.x == nodes[min_index].node.x && edges[i].start.y == nodes[min_index].node.y) {
        int g = nodes[min_index].g + 1;
        int h = abs(edges[i].end.x - end_x) + abs(edges[i].end.y - end_y);
        if (g + h < nodes[edges[i].end.x].f) {
          set_g_value(nodes, edges[i].end.x, g);
          set_h_value(nodes, edges[i].end.x, h);
          set_f_value(nodes, edges[i].end.x);
        }
      }
    }

    min_index = get_min_f_value(nodes);
  }
}

int main() {
  Node nodes[MAX_NODES];
  Edge edges[MAX_EDGES];

  a_star(nodes, edges, 0, 0, 3, 4);

  return 0;
}