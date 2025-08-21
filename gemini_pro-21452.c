//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

typedef struct vertex {
  int data;
  struct vertex *next;
} vertex;

typedef struct graph {
  int num_vertices;
  vertex *vertices[MAX_VERTICES];
} graph;

void init_graph(graph *g) {
  g->num_vertices = 0;
  for (int i = 0; i < MAX_VERTICES; i++) {
    g->vertices[i] = NULL;
  }
}

void add_vertex(graph *g, int data) {
  vertex *new_vertex = (vertex *)malloc(sizeof(vertex));
  new_vertex->data = data;
  new_vertex->next = NULL;
  g->vertices[g->num_vertices++] = new_vertex;
}

void add_edge(graph *g, int v1, int v2) {
  vertex *v1_vertex = g->vertices[v1];
  vertex *v2_vertex = g->vertices[v2];

  vertex *new_edge = (vertex *)malloc(sizeof(vertex));
  new_edge->data = v2;
  new_edge->next = v1_vertex->next;
  v1_vertex->next = new_edge;

  new_edge = (vertex *)malloc(sizeof(vertex));
  new_edge->data = v1;
  new_edge->next = v2_vertex->next;
  v2_vertex->next = new_edge;
}

void print_graph(graph *g) {
  for (int i = 0; i < g->num_vertices; i++) {
    vertex *v = g->vertices[i];
    printf("Vertex %d: ", v->data);
    while (v != NULL) {
      printf("%d ", v->data);
      v = v->next;
    }
    printf("\n");
  }
}

int main() {
  graph g;
  init_graph(&g);

  add_vertex(&g, 0);
  add_vertex(&g, 1);
  add_vertex(&g, 2);
  add_vertex(&g, 3);
  add_vertex(&g, 4);

  add_edge(&g, 0, 1);
  add_edge(&g, 0, 2);
  add_edge(&g, 1, 2);
  add_edge(&g, 1, 3);
  add_edge(&g, 2, 3);
  add_edge(&g, 3, 4);

  print_graph(&g);

  return 0;
}