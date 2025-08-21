//Gemma-7B DATASET v1.0 Category: Graph representation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node* next;
  struct Node* prev;
};

struct Graph {
  struct Node** adjList;
  int numVertices;
  int numEdges;
};

void insertVertex(struct Graph* graph, int data) {
  struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
  newNode->data = data;
  newNode->next = NULL;
  newNode->prev = NULL;

  if (graph->adjList == NULL) {
    graph->adjList = (struct Node**)malloc(sizeof(struct Node*) * graph->numVertices);
  }

  graph->adjList[graph->numVertices++] = newNode;
}

void insertEdge(struct Graph* graph, int src, int dest) {
  struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
  newNode->data = dest;
  newNode->next = NULL;
  newNode->prev = NULL;

  insertVertex(graph, src);

  graph->adjList[src]->next = newNode;
  graph->numEdges++;
}

int main() {
  struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
  graph->numVertices = 5;
  graph->numEdges = 0;
  graph->adjList = NULL;

  insertVertex(graph, 0);
  insertVertex(graph, 1);
  insertVertex(graph, 2);
  insertVertex(graph, 3);
  insertVertex(graph, 4);

  insertEdge(graph, 0, 1);
  insertEdge(graph, 1, 2);
  insertEdge(graph, 2, 3);
  insertEdge(graph, 3, 4);

  for (int i = 0; i < graph->numVertices; i++) {
    struct Node* node = graph->adjList[i];
    while (node) {
      printf("%d ", node->data);
      node = node->next;
    }
    printf("\n");
  }

  return 0;
}