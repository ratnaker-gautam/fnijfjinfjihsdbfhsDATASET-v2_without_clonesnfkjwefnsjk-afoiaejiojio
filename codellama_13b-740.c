//Code Llama-13B DATASET v1.0 Category: Graph representation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
  int id;
  int weight;
} Edge;

typedef struct {
  int id;
  int degree;
  Edge edges[MAX_EDGES];
} Node;

typedef struct {
  int n_nodes;
  int n_edges;
  Node nodes[MAX_NODES];
} Graph;

void add_node(Graph* graph, int id) {
  if (graph->n_nodes >= MAX_NODES) {
    printf("Error: Graph is full.\n");
    return;
  }

  Node node;
  node.id = id;
  node.degree = 0;

  graph->nodes[graph->n_nodes] = node;
  graph->n_nodes++;
}

void add_edge(Graph* graph, int id1, int id2, int weight) {
  if (graph->n_edges >= MAX_EDGES) {
    printf("Error: Graph is full.\n");
    return;
  }

  int node1_index = -1;
  int node2_index = -1;

  for (int i = 0; i < graph->n_nodes; i++) {
    if (graph->nodes[i].id == id1) {
      node1_index = i;
    } else if (graph->nodes[i].id == id2) {
      node2_index = i;
    }
  }

  if (node1_index == -1 || node2_index == -1) {
    printf("Error: Nodes not found.\n");
    return;
  }

  graph->nodes[node1_index].edges[graph->nodes[node1_index].degree] = (Edge){id2, weight};
  graph->nodes[node1_index].degree++;

  graph->nodes[node2_index].edges[graph->nodes[node2_index].degree] = (Edge){id1, weight};
  graph->nodes[node2_index].degree++;

  graph->n_edges++;
}

void print_graph(Graph* graph) {
  printf("Nodes: %d\n", graph->n_nodes);
  printf("Edges: %d\n", graph->n_edges);

  for (int i = 0; i < graph->n_nodes; i++) {
    printf("Node %d: %d\n", graph->nodes[i].id, graph->nodes[i].degree);
    for (int j = 0; j < graph->nodes[i].degree; j++) {
      printf("  Edge %d: %d, %d\n", j, graph->nodes[i].edges[j].id, graph->nodes[i].edges[j].weight);
    }
  }
}

int main() {
  Graph graph;
  graph.n_nodes = 0;
  graph.n_edges = 0;

  add_node(&graph, 1);
  add_node(&graph, 2);
  add_node(&graph, 3);
  add_node(&graph, 4);

  add_edge(&graph, 1, 2, 5);
  add_edge(&graph, 1, 3, 10);
  add_edge(&graph, 2, 4, 15);
  add_edge(&graph, 3, 4, 20);

  print_graph(&graph);

  return 0;
}