//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: future-proof
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

typedef struct {
  int num_vertices;
  bool adjacency_matrix[MAX_VERTICES][MAX_VERTICES];
} graph_t;

void graph_init(graph_t* graph, int num_vertices) {
  graph->num_vertices = num_vertices;
  for (int i = 0; i < num_vertices; i++) {
    for (int j = 0; j < num_vertices; j++) {
      graph->adjacency_matrix[i][j] = false;
    }
  }
}

void graph_add_edge(graph_t* graph, int vertex1, int vertex2) {
  if (vertex1 < 0 || vertex1 >= graph->num_vertices || vertex2 < 0 || vertex2 >= graph->num_vertices) {
    fprintf(stderr, "Invalid vertex indices\n");
    return;
  }
  graph->adjacency_matrix[vertex1][vertex2] = true;
}

bool graph_has_edge(const graph_t* graph, int vertex1, int vertex2) {
  if (vertex1 < 0 || vertex1 >= graph->num_vertices || vertex2 < 0 || vertex2 >= graph->num_vertices) {
    fprintf(stderr, "Invalid vertex indices\n");
    return false;
  }
  return graph->adjacency_matrix[vertex1][vertex2];
}

void graph_print(const graph_t* graph) {
  for (int i = 0; i < graph->num_vertices; i++) {
    for (int j = 0; j < graph->num_vertices; j++) {
      printf("%d ", graph->adjacency_matrix[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Create a graph with 5 vertices
  graph_t graph;
  graph_init(&graph, 5);

  // Add edges to the graph
  graph_add_edge(&graph, 0, 1);
  graph_add_edge(&graph, 0, 2);
  graph_add_edge(&graph, 1, 3);
  graph_add_edge(&graph, 1, 4);
  graph_add_edge(&graph, 2, 3);
  graph_add_edge(&graph, 3, 4);

  // Print the adjacency matrix of the graph
  graph_print(&graph);

  // Check if there is an edge between vertex 0 and vertex 1
  bool has_edge = graph_has_edge(&graph, 0, 1);
  if (has_edge) {
    printf("There is an edge between vertex 0 and vertex 1\n");
  } else {
    printf("There is no edge between vertex 0 and vertex 1\n");
  }

  return 0;
}