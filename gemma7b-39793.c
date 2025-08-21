//Gemma-7B DATASET v1.0 Category: Graph representation ; Style: curious
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  struct Node* next;
  int data;
} Node;

struct Graph {
  Node** adjacencyList;
  int numVertices;
  int numEdges;
};

void insertVertex(struct Graph* graph, int data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (graph->adjacencyList == NULL) {
    graph->adjacencyList = malloc(sizeof(Node*) * graph->numVertices);
  }

  graph->adjacencyList[graph->numVertices++] = newNode;
}

void insertEdge(struct Graph* graph, int src, int dest) {
  Node* srcNode = graph->adjacencyList[src];
  Node* destNode = graph->adjacencyList[dest];

  if (srcNode == NULL || destNode == NULL) {
    return;
  }

  srcNode->next = destNode;
  graph->numEdges++;
}

int main() {
  struct Graph* graph = malloc(sizeof(struct Graph));
  graph->numVertices = 5;
  graph->numEdges = 0;
  graph->adjacencyList = NULL;

  insertVertex(graph, 1);
  insertVertex(graph, 2);
  insertVertex(graph, 3);
  insertVertex(graph, 4);
  insertVertex(graph, 5);

  insertEdge(graph, 1, 2);
  insertEdge(graph, 2, 3);
  insertEdge(graph, 3, 4);
  insertEdge(graph, 4, 5);

  for (int i = 0; i < graph->numVertices; i++) {
    printf("Vertex %d: ", graph->adjacencyList[i]->data);
    for (Node* node = graph->adjacencyList[i]->next; node; node = node->next) {
      printf("-> ");
      printf("Vertex %d ", node->data);
    }
    printf("\n");
  }

  return 0;
}