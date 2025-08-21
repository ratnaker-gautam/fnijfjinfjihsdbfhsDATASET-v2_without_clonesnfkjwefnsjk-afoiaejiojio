//Gemma-7B DATASET v1.0 Category: Graph representation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct Node {
  struct Node* next;
  int data;
  char label[20];
} Node;

typedef struct Graph {
  struct Node** adjacencyList;
  int numVertices;
  char** graphName;
} Graph;

Graph* createGraph(int numVertices, char** graphName) {
  Graph* graph = (Graph*)malloc(sizeof(Graph));
  graph->numVertices = numVertices;
  graph->adjacencyList = (struct Node**)malloc(numVertices * sizeof(struct Node*));
  graph->graphName = graphName;

  return graph;
}

void addEdge(Graph* graph, int srcVertex, int destVertex) {
  struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
  newNode->data = destVertex;
  newNode->next = NULL;

  if (graph->adjacencyList[srcVertex] == NULL) {
    graph->adjacencyList[srcVertex] = newNode;
  } else {
    graph->adjacencyList[srcVertex]->next = newNode;
  }
}

void printGraph(Graph* graph) {
  for (int i = 0; i < graph->numVertices; i++) {
    struct Node* current = graph->adjacencyList[i];
    printf("%s:", graph->graphName[i]);
    while (current) {
      printf(" -> %s", graph->graphName[current->data]);
      current = current->next;
    }
    printf("\n");
  }
}

int main() {
  char** graphName = (char**)malloc(5 * sizeof(char*));
  graphName[0] = "A";
  graphName[1] = "B";
  graphName[2] = "C";
  graphName[3] = "D";
  graphName[4] = "E";

  Graph* graph = createGraph(5, graphName);
  addEdge(graph, 0, 1);
  addEdge(graph, 0, 2);
  addEdge(graph, 1, 2);
  addEdge(graph, 1, 3);
  addEdge(graph, 2, 4);

  printGraph(graph);

  return 0;
}