//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Donald Knuth
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define V 5

// Number of vertices in the graph
int graph[V][V] = {
  {0, 1, 0, 0, 0},
  {1, 0, 1, 0, 0},
  {0, 1, 0, 1, 0},
  {0, 0, 1, 0, 1},
  {0, 0, 1, 1, 0}
};

// Function to add an edge to the graph
void addedge(int u, int v) {
  graph[u][v] = 1;
  graph[v][u] = 1;
}

// Function to perform depth-first search on the graph
void dfs(int v, int visited[]) {
  visited[v] = 1;
  printf("%d ", v);

  int i;
  for(i = 0; i < V; i++) {
    if(graph[v][i] == 1 && visited[i] == 0) {
      dfs(i, visited);
    }
  }
}

// Main function to test the graph
int main() {
  int i, j;

  // Test the graph by performing depth-first search
  int visited[V];
  for(i = 0; i < V; i++) {
    visited[i] = 0;
  }

  printf("Depth-first search traversal starting from vertex 0:\n");
  dfs(0, visited);

  printf("\n");

  return 0;
}