//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

// Graph data structure
typedef struct Graph {
  int V;  // Number of vertices
  int **adj;  // Adjacency matrix
} Graph;

// Create a new graph with V vertices
Graph* createGraph(int V) {
  Graph* g = (Graph*)malloc(sizeof(Graph));
  g->V = V;

  // Allocate memory for adjacency matrix
  g->adj = (int**)malloc(V * sizeof(int*));
  for (int i = 0; i < V; i++) {
    g->adj[i] = (int*)malloc(V * sizeof(int));
  }

  // Initialize adjacency matrix to 0
  for (int i = 0; i < V; i++) {
    for (int j = 0; j < V; j++) {
      g->adj[i][j] = 0;
    }
  }

  return g;
}

// Free the memory allocated for the graph
void freeGraph(Graph* g) {
  for (int i = 0; i < g->V; i++) {
    free(g->adj[i]);
  }
  free(g->adj);
  free(g);
}

// Add an edge to the graph
void addEdge(Graph* g, int u, int v) {
  g->adj[u][v] = 1;
  g->adj[v][u] = 1;
}

// Check if the graph is connected
int isConnected(Graph* g) {
  // Perform DFS from vertex 0
  int visited[g->V];
  for (int i = 0; i < g->V; i++) {
    visited[i] = 0;
  }
  dfs(g, 0, visited);

  // Check if all vertices were visited
  for (int i = 0; i < g->V; i++) {
    if (visited[i] == 0) {
      return 0;
    }
  }

  return 1;
}

// Perform DFS from vertex v
void dfs(Graph* g, int v, int* visited) {
  visited[v] = 1;
  for (int i = 0; i < g->V; i++) {
    if (g->adj[v][i] == 1 && visited[i] == 0) {
      dfs(g, i, visited);
    }
  }
}

// Check if the graph is bipartite
int isBipartite(Graph* g) {
  // Check if the graph is connected
  if (!isConnected(g)) {
    return 0;
  }

  // Perform BFS from vertex 0 and assign colors to vertices
  int color[g->V];
  for (int i = 0; i < g->V; i++) {
    color[i] = -1;
  }
  color[0] = 0;
  int q[g->V];
  int front = 0, rear = 0;
  q[rear++] = 0;
  while (front != rear) {
    int v = q[front++];
    for (int i = 0; i < g->V; i++) {
      if (g->adj[v][i] == 1 && color[i] == -1) {
        color[i] = 1 - color[v];
        q[rear++] = i;
      } else if (g->adj[v][i] == 1 && color[i] == color[v]) {
        return 0;
      }
    }
  }

  return 1;
}

// Print the graph
void printGraph(Graph* g) {
  for (int i = 0; i < g->V; i++) {
    for (int j = 0; j < g->V; j++) {
      printf("%d ", g->adj[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Create a graph with 4 vertices
  Graph* g = createGraph(4);

  // Add edges to the graph
  addEdge(g, 0, 1);
  addEdge(g, 1, 2);
  addEdge(g, 2, 3);
  addEdge(g, 3, 0);

  // Print the graph
  printGraph(g);

  // Check if the graph is connected
  if (isConnected(g)) {
    printf("The graph is connected.\n");
  } else {
    printf("The graph is not connected.\n");
  }

  // Check if the graph is bipartite
  if (isBipartite(g)) {
    printf("The graph is bipartite.\n");
  } else {
    printf("The graph is not bipartite.\n");
  }

  // Free the memory allocated for the graph
  freeGraph(g);

  return 0;
}