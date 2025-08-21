//Gemma-7B DATASET v1.0 Category: Data structures visualization ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Node {
  int data;
  struct Node* next;
  struct Node* prev;
};

struct Graph {
  struct Node** adjacencyList;
  int numVertices;
};

void insertNode(struct Graph* graph, int data) {
  struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
  newNode->data = data;
  newNode->next = NULL;
  newNode->prev = NULL;

  if (graph->adjacencyList == NULL) {
    graph->adjacencyList = (struct Node**)malloc(MAX * sizeof(struct Node*));
    graph->numVertices = 0;
  }

  graph->adjacencyList[graph->numVertices++] = newNode;
}

void traverseGraph(struct Graph* graph) {
  for (int i = 0; i < graph->numVertices; i++) {
    struct Node* current = graph->adjacencyList[i];
    printf("Vertex %d: ", i);
    while (current) {
      printf("%d ", current->data);
      current = current->next;
    }
    printf("\n");
  }
}

int main() {
  struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
  graph->adjacencyList = NULL;
  graph->numVertices = 0;

  insertNode(graph, 1);
  insertNode(graph, 2);
  insertNode(graph, 3);
  insertNode(graph, 4);
  insertNode(graph, 5);

  traverseGraph(graph);

  return 0;
}