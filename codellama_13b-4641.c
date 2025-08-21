//Code Llama-13B DATASET v1.0 Category: Graph representation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct node {
  int id;
  struct node *next;
} node_t;

typedef struct edge {
  int src;
  int dst;
  struct edge *next;
} edge_t;

typedef struct graph {
  node_t *nodes[MAX_NODES];
  edge_t *edges[MAX_EDGES];
  int num_nodes;
  int num_edges;
} graph_t;

void add_node(graph_t *graph, int id) {
  node_t *node = malloc(sizeof(node_t));
  node->id = id;
  node->next = graph->nodes[id];
  graph->nodes[id] = node;
  graph->num_nodes++;
}

void add_edge(graph_t *graph, int src, int dst) {
  edge_t *edge = malloc(sizeof(edge_t));
  edge->src = src;
  edge->dst = dst;
  edge->next = graph->edges[src];
  graph->edges[src] = edge;
  graph->num_edges++;
}

void print_graph(graph_t *graph) {
  for (int i = 0; i < graph->num_nodes; i++) {
    node_t *node = graph->nodes[i];
    printf("%d:", node->id);
    edge_t *edge = node->next;
    while (edge != NULL) {
      printf(" %d", edge->dst);
      edge = edge->next;
    }
    printf("\n");
  }
}

int main() {
  graph_t *graph = malloc(sizeof(graph_t));
  memset(graph, 0, sizeof(graph_t));

  add_node(graph, 1);
  add_node(graph, 2);
  add_node(graph, 3);
  add_node(graph, 4);

  add_edge(graph, 1, 2);
  add_edge(graph, 1, 3);
  add_edge(graph, 2, 3);
  add_edge(graph, 2, 4);
  add_edge(graph, 3, 4);

  print_graph(graph);

  return 0;
}