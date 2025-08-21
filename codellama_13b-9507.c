//Code Llama-13B DATASET v1.0 Category: Graph Coloring Problem ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
  int from;
  int to;
} Edge;

typedef struct {
  int id;
  int color;
  int degree;
} Node;

void print_solution(Node *nodes, int num_nodes) {
  for (int i = 0; i < num_nodes; i++) {
    printf("Node %d: color %d\n", nodes[i].id, nodes[i].color);
  }
}

void graph_coloring(Node *nodes, int num_nodes, Edge *edges, int num_edges) {
  for (int i = 0; i < num_nodes; i++) {
    nodes[i].color = 0;
  }

  for (int i = 0; i < num_edges; i++) {
    int from = edges[i].from;
    int to = edges[i].to;

    if (nodes[from].color == nodes[to].color) {
      nodes[from].color++;
    }
  }

  print_solution(nodes, num_nodes);
}

int main() {
  int num_nodes = 5;
  int num_edges = 6;

  Node nodes[num_nodes];
  Edge edges[num_edges];

  nodes[0].id = 0;
  nodes[1].id = 1;
  nodes[2].id = 2;
  nodes[3].id = 3;
  nodes[4].id = 4;

  edges[0].from = 0;
  edges[0].to = 1;
  edges[1].from = 1;
  edges[1].to = 2;
  edges[2].from = 2;
  edges[2].to = 3;
  edges[3].from = 3;
  edges[3].to = 4;
  edges[4].from = 4;
  edges[4].to = 0;
  edges[5].from = 1;
  edges[5].to = 3;

  graph_coloring(nodes, num_nodes, edges, num_edges);

  return 0;
}