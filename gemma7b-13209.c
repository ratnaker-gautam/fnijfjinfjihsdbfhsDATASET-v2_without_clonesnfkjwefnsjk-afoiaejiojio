//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 10

typedef struct Vertex {
  char name;
  struct Vertex **neighbors;
  int visited;
} Vertex;

void map_topology(Vertex **vertices) {
  for (int i = 0; i < MAX_VERTICES; i++) {
    vertices[i] = (Vertex *)malloc(sizeof(Vertex));
    vertices[i]->name = 'A' + i;
    vertices[i]->neighbors = NULL;
    vertices[i]->visited = 0;
  }

  // Create the topology
  vertices[0]->neighbors = vertices[1];
  vertices[0]->neighbors = vertices[2];
  vertices[1]->neighbors = vertices[2];
  vertices[1]->neighbors = vertices[3];
  vertices[2]->neighbors = vertices[3];
  vertices[2]->neighbors = vertices[4];
  vertices[3]->neighbors = vertices[4];
  vertices[3]->neighbors = vertices[5];
  vertices[4]->neighbors = vertices[5];
  vertices[4]->neighbors = vertices[6];
  vertices[5]->neighbors = vertices[6];
  vertices[5]->neighbors = vertices[7];
  vertices[6]->neighbors = vertices[7];
  vertices[6]->neighbors = vertices[8];
  vertices[7]->neighbors = vertices[8];
  vertices[7]->neighbors = vertices[9];
  vertices[8]->neighbors = vertices[9];

  // Map the topology
  map_topology_graph(vertices);
}

void map_topology_graph(Vertex **vertices) {
  for (int i = 0; i < MAX_VERTICES; i++) {
    printf("%c ", vertices[i]->name);
    for (Vertex *neighbor = vertices[i]->neighbors; neighbor; neighbor = neighbor->neighbors) {
      printf("%c ", neighbor->name);
    }
    printf("\n");
  }
}

int main() {
  Vertex **vertices = (Vertex **)malloc(MAX_VERTICES * sizeof(Vertex));
  map_topology(vertices);
  map_topology_graph(vertices);

  return 0;
}