//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int data;
  struct node *next;
} node;

typedef struct graph {
  int numVertices;
  node **adjLists;
} graph;

// create a new graph with n vertices
graph* createGraph(int n) {
  graph *g = malloc(sizeof(graph));
  g->numVertices = n;
  g->adjLists = malloc(n * sizeof(node *));
  for (int i = 0; i < n; i++) {
    g->adjLists[i] = NULL;
  }
  return g;
}

// add an edge to the graph
void addEdge(graph *g, int src, int dest) {
  node *newNode = malloc(sizeof(node));
  newNode->data = dest;
  newNode->next = g->adjLists[src];
  g->adjLists[src] = newNode;
}

// print the graph
void printGraph(graph *g) {
  for (int i = 0; i < g->numVertices; i++) {
    node *temp = g->adjLists[i];
    printf("Vertex %d: ", i);
    while (temp) {
      printf("%d -> ", temp->data);
      temp = temp->next;
    }
    printf("\n");
  }
}

// depth-first search
void DFS(graph *g, int start) {
  int visited[g->numVertices];
  for (int i = 0; i < g->numVertices; i++) {
    visited[i] = 0;
  }

  DFSUtil(g, start, visited);
}

// depth-first search utility function
void DFSUtil(graph *g, int v, int *visited) {
  visited[v] = 1;
  printf("%d ", v);

  node *temp = g->adjLists[v];
  while (temp) {
    if (!visited[temp->data]) {
      DFSUtil(g, temp->data, visited);
    }
    temp = temp->next;
  }
}

int main() {
  // create a graph with 4 vertices
  graph *g = createGraph(4);

  // add edges to the graph
  addEdge(g, 0, 1);
  addEdge(g, 0, 2);
  addEdge(g, 1, 2);
  addEdge(g, 2, 3);

  // print the graph
  printGraph(g);

  // perform depth-first search starting from vertex 2
  DFS(g, 2);

  return 0;
}