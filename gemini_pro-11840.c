//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Number of vertices
#define V 4

// Graph coloring problem
void graphColoring(bool graph[V][V], int color[], int v, int c) {
  // Check if the vertex is already colored
  if (color[v] != 0) {
    return;
  }

  // Try all possible colors
  for (int i = 1; i <= c; i++) {
    // Check if the color is available
    bool available = true;
    for (int j = 0; j < V; j++) {
      // Check if the adjacent vertices are colored with the same color
      if (graph[v][j] && color[j] == i) {
        available = false;
        break;
      }
    }

    // If the color is available, assign it to the vertex
    if (available) {
      color[v] = i;
      return;
    }
  }
}

// Check if the graph is colored properly
bool isGraphColoredProperly(bool graph[V][V], int color[]) {
  // Check if any two adjacent vertices are colored with the same color
  for (int i = 0; i < V; i++) {
    for (int j = i + 1; j < V; j++) {
      if (graph[i][j] && color[i] == color[j]) {
        return false;
      }
    }
  }

  return true;
}

// Print the colored graph
void printGraph(int color[]) {
  // Print the vertices and their colors
  for (int i = 0; i < V; i++) {
    printf("Vertex %d: Color %d\n", i, color[i]);
  }
}

// Main function
int main() {
  // Create the adjacency matrix of the graph
  bool graph[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
  };

  // Initialize the color array
  int color[V] = {0, 0, 0, 0};

  // Color the graph
  for (int i = 0; i < V; i++) {
    graphColoring(graph, color, i, 3);
  }

  // Check if the graph is colored properly
  if (isGraphColoredProperly(graph, color)) {
    // Print the colored graph
    printGraph(color);
  } else {
    // Graph is not colored properly
    printf("Graph cannot be colored properly.");
  }

  return 0;
}