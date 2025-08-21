//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100

typedef struct Node {
  int index;
  struct Node* parent;
  struct Node** children;
} Node;

Node** graph = NULL;

void insertVertex(int index) {
  if (graph == NULL) {
    graph = (Node**)malloc(sizeof(Node*) * MAX_VERTICES);
  }

  graph[index] = (Node*)malloc(sizeof(Node));
  graph[index]->index = index;
  graph[index]->parent = NULL;
  graph[index]->children = NULL;
}

void insertEdge(int parentIndex, int childIndex) {
  Node* parent = graph[parentIndex];
  Node* child = graph[childIndex];

  if (parent->children == NULL) {
    parent->children = (Node**)malloc(sizeof(Node*) * MAX_VERTICES);
  }

  parent->children[childIndex] = child;
  child->parent = parent;
}

void traverseGraph() {
  for (int i = 0; i < MAX_VERTICES; i++) {
    if (graph[i] != NULL) {
      printf("Vertex %d: ", graph[i]->index);
      traverseChildren(graph[i]);
      printf("\n");
    }
  }
}

void traverseChildren(Node* node) {
  if (node->children) {
    for (int i = 0; i < MAX_VERTICES; i++) {
      if (node->children[i] != NULL) {
        printf("  Child: Vertex %d ", node->children[i]->index);
      }
    }
  }
}

int main() {
  insertVertex(0);
  insertVertex(1);
  insertVertex(2);
  insertVertex(3);
  insertVertex(4);

  insertEdge(0, 1);
  insertEdge(0, 2);
  insertEdge(1, 3);
  insertEdge(2, 4);

  traverseGraph();

  return 0;
}