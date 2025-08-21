//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Graph data structure
typedef struct graph {
  int vertices;
  int edges;
  int **adj_matrix;
  char **vertex_names;
} graph;

// Create a new graph
graph *create_graph(int vertices) {
  graph *g = (graph *)malloc(sizeof(graph));
  g->vertices = vertices;
  g->edges = 0;
  g->adj_matrix = (int **)malloc(vertices * sizeof(int *));
  for (int i = 0; i < vertices; i++) {
    g->adj_matrix[i] = (int *)malloc(vertices * sizeof(int));
    for (int j = 0; j < vertices; j++) {
      g->adj_matrix[i][j] = 0;
    }
  }
  g->vertex_names = (char **)malloc(vertices * sizeof(char *));
  for (int i = 0; i < vertices; i++) {
    g->vertex_names[i] = (char *)malloc(10 * sizeof(char));
    sprintf(g->vertex_names[i], "v%d", i);
  }
  return g;
}

// Free the memory allocated for the graph
void free_graph(graph *g) {
  for (int i = 0; i < g->vertices; i++) {
    free(g->adj_matrix[i]);
  }
  free(g->adj_matrix);
  for (int i = 0; i < g->vertices; i++) {
    free(g->vertex_names[i]);
  }
  free(g->vertex_names);
  free(g);
}

// Add an edge to the graph
void add_edge(graph *g, int source, int destination) {
  if (source >= g->vertices || source < 0 || destination >= g->vertices || destination < 0) {
    printf("Invalid vertex\n");
    return;
  }
  g->adj_matrix[source][destination] = 1;
  g->edges++;
}

// Remove an edge from the graph
void remove_edge(graph *g, int source, int destination) {
  if (source >= g->vertices || source < 0 || destination >= g->vertices || destination < 0) {
    printf("Invalid vertex\n");
    return;
  }
  g->adj_matrix[source][destination] = 0;
  g->edges--;
}

// Print the graph
void print_graph(graph *g) {
  printf("  ");
  for (int i = 0; i < g->vertices; i++) {
    printf("%s ", g->vertex_names[i]);
  }
  printf("\n");
  for (int i = 0; i < g->vertices; i++) {
    printf("%s ", g->vertex_names[i]);
    for (int j = 0; j < g->vertices; j++) {
      printf("%d ", g->adj_matrix[i][j]);
    }
    printf("\n");
  }
}

// Depth-first search
void dfs(graph *g, int start) {
  int visited[g->vertices];
  for (int i = 0; i < g->vertices; i++) {
    visited[i] = 0;
  }
  dfs_visit(g, start, visited);
}

// Depth-first search visit
void dfs_visit(graph *g, int vertex, int *visited) {
  if (visited[vertex] == 1) {
    return;
  }
  visited[vertex] = 1;
  printf("%s ", g->vertex_names[vertex]);
  for (int i = 0; i < g->vertices; i++) {
    if (g->adj_matrix[vertex][i] == 1) {
      dfs_visit(g, i, visited);
    }
  }
}

// Breadth-first search
void bfs(graph *g, int start) {
  int visited[g->vertices];
  for (int i = 0; i < g->vertices; i++) {
    visited[i] = 0;
  }
  int queue[g->vertices];
  int front = 0;
  int rear = 0;
  queue[rear] = start;
  rear++;
  while (front != rear) {
    int vertex = queue[front];
    front++;
    if (visited[vertex] == 1) {
      continue;
    }
    visited[vertex] = 1;
    printf("%s ", g->vertex_names[vertex]);
    for (int i = 0; i < g->vertices; i++) {
      if (g->adj_matrix[vertex][i] == 1) {
        queue[rear] = i;
        rear++;
      }
    }
  }
}

// Main function
int main() {
  // Create a graph
  graph *g = create_graph(5);

  // Add edges to the graph
  add_edge(g, 0, 1);
  add_edge(g, 1, 2);
  add_edge(g, 2, 3);
  add_edge(g, 3, 4);

  // Print the graph
  print_graph(g);

  // Depth-first search
  printf("Depth-first search: ");
  dfs(g, 0);
  printf("\n");

  // Breadth-first search
  printf("Breadth-first search: ");
  bfs(g, 0);
  printf("\n");

  // Free the memory allocated for the graph
  free_graph(g);

  return 0;
}