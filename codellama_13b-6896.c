//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_SIZE 100

typedef struct {
  int row;
  int col;
  int cost;
} node_t;

typedef struct {
  node_t* nodes;
  int num_nodes;
} graph_t;

int main() {
  graph_t graph = {0};
  graph.num_nodes = MAX_SIZE;
  graph.nodes = (node_t*)malloc(graph.num_nodes * sizeof(node_t));
  if (graph.nodes == NULL) {
    fprintf(stderr, "Failed to allocate memory for graph nodes\n");
    return 1;
  }
  // Initialize the graph
  for (int i = 0; i < graph.num_nodes; i++) {
    graph.nodes[i].row = i / MAX_COLS;
    graph.nodes[i].col = i % MAX_COLS;
    graph.nodes[i].cost = 0;
  }
  // Add edges to the graph
  for (int i = 0; i < graph.num_nodes; i++) {
    node_t* node = &graph.nodes[i];
    if (node->row > 0) {
      node_t* up_node = &graph.nodes[i - MAX_COLS];
      up_node->cost = 1;
    }
    if (node->row < MAX_ROWS - 1) {
      node_t* down_node = &graph.nodes[i + MAX_COLS];
      down_node->cost = 1;
    }
    if (node->col > 0) {
      node_t* left_node = &graph.nodes[i - 1];
      left_node->cost = 1;
    }
    if (node->col < MAX_COLS - 1) {
      node_t* right_node = &graph.nodes[i + 1];
      right_node->cost = 1;
    }
  }
  // Print the graph
  for (int i = 0; i < graph.num_nodes; i++) {
    node_t* node = &graph.nodes[i];
    printf("%d %d %d\n", node->row, node->col, node->cost);
  }
  return 0;
}