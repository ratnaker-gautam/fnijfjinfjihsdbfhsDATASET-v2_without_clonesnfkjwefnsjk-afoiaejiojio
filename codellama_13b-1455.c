//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 10
#define MAX_EDGES 20

typedef struct {
  int x;
  int y;
} Node;

typedef struct {
  int src;
  int dest;
  int weight;
} Edge;

typedef struct {
  Node nodes[MAX_NODES];
  Edge edges[MAX_EDGES];
  int num_nodes;
  int num_edges;
} Graph;

void init_graph(Graph *graph) {
  for (int i = 0; i < MAX_NODES; i++) {
    graph->nodes[i].x = rand() % 100;
    graph->nodes[i].y = rand() % 100;
  }
  graph->num_nodes = MAX_NODES;
  graph->num_edges = MAX_EDGES;
  for (int i = 0; i < MAX_EDGES; i++) {
    graph->edges[i].src = rand() % MAX_NODES;
    graph->edges[i].dest = rand() % MAX_NODES;
    graph->edges[i].weight = rand() % 100;
  }
}

void print_graph(Graph *graph) {
  printf("Nodes: \n");
  for (int i = 0; i < graph->num_nodes; i++) {
    printf("[%d] = (%d, %d)\n", i, graph->nodes[i].x, graph->nodes[i].y);
  }
  printf("Edges: \n");
  for (int i = 0; i < graph->num_edges; i++) {
    printf("[%d] = (%d, %d, %d)\n", i, graph->edges[i].src, graph->edges[i].dest, graph->edges[i].weight);
  }
}

int main() {
  Graph graph;
  init_graph(&graph);
  print_graph(&graph);
  return 0;
}