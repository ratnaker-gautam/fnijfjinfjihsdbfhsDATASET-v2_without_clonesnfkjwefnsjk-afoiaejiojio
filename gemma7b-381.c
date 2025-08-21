//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 10

typedef struct Vertex {
  char name;
  struct Vertex* adjacentVertices[MAX_VERTICES];
  int numConnections;
} Vertex;

void traverseNetwork(Vertex* vertex) {
  printf("%c ", vertex->name);
  for (int i = 0; i < vertex->numConnections; i++) {
    traverseNetwork(vertex->adjacentVertices[i]);
  }
}

int main() {
  Vertex* vertices[MAX_VERTICES];
  for (int i = 0; i < MAX_VERTICES; i++) {
    vertices[i] = NULL;
  }

  vertices[0] = malloc(sizeof(Vertex));
  vertices[0]->name = 'A';
  vertices[0]->numConnections = 3;
  vertices[0]->adjacentVertices[0] = vertices[2];
  vertices[0]->adjacentVertices[1] = vertices[3];
  vertices[0]->adjacentVertices[2] = vertices[4];

  vertices[1] = malloc(sizeof(Vertex));
  vertices[1]->name = 'B';
  vertices[1]->numConnections = 2;
  vertices[1]->adjacentVertices[0] = vertices[0];
  vertices[1]->adjacentVertices[1] = vertices[3];

  vertices[2] = malloc(sizeof(Vertex));
  vertices[2]->name = 'C';
  vertices[2]->numConnections = 3;
  vertices[2]->adjacentVertices[0] = vertices[0];
  vertices[2]->adjacentVertices[1] = vertices[4];
  vertices[2]->adjacentVertices[2] = vertices[5];

  vertices[3] = malloc(sizeof(Vertex));
  vertices[3]->name = 'D';
  vertices[3]->numConnections = 3;
  vertices[3]->adjacentVertices[0] = vertices[0];
  vertices[3]->adjacentVertices[1] = vertices[1];
  vertices[3]->adjacentVertices[2] = vertices[5];

  vertices[4] = malloc(sizeof(Vertex));
  vertices[4]->name = 'E';
  vertices[4]->numConnections = 3;
  vertices[4]->adjacentVertices[0] = vertices[0];
  vertices[4]->adjacentVertices[1] = vertices[2];
  vertices[4]->adjacentVertices[2] = vertices[5];

  vertices[5] = malloc(sizeof(Vertex));
  vertices[5]->name = 'F';
  vertices[5]->numConnections = 2;
  vertices[5]->adjacentVertices[0] = vertices[2];
  vertices[5]->adjacentVertices[1] = vertices[3];

  traverseNetwork(vertices[0]);

  return 0;
}