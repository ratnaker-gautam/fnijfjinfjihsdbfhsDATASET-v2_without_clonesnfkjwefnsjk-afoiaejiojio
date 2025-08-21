//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Number of vertices in the graph
#define V 4

// Function to check if the given color is valid for the given vertex
int isSafe(int graph[V][V], int color[], int v, int c) {
  for (int i = 0; i < V; i++) {
    if (graph[v][i] && color[i] == c) {
      return 0;
    }
  }
  return 1;
}

// Function to find a valid coloring for the graph using backtracking
int graphColoring(int graph[V][V], int m, int color[], int v) {
  // If all vertices have been colored, return true
  if (v == V) {
    return 1;
  }

  // Try all possible colors for the current vertex
  for (int c = 1; c <= m; c++) {
    // If the current color is valid for the current vertex
    if (isSafe(graph, color, v, c)) {
      // Assign the current color to the current vertex
      color[v] = c;

      // Recursively color the remaining vertices
      if (graphColoring(graph, m, color, v + 1)) {
        return 1;
      }

      // If the recursive call returns false, then the current color is not valid, so unassign the color from the current vertex
      color[v] = 0;
    }
  }

  // If no valid color was found for the current vertex, then return false
  return 0;
}

// Function to print the coloring of the graph
void printSolution(int color[]) {
  printf("The coloring of the graph is:\n");
  for (int i = 0; i < V; i++) {
    printf("%d ", color[i]);
  }
  printf("\n");
}

// Main function to test the graph coloring algorithm
int main() {
  // Create an adjacency matrix for the graph
  int graph[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
  };

  // Number of colors
  int m = 3;

  // Array to store the coloring of the vertices
  int color[V];

  // Initialize the coloring array to all zeros
  for (int i = 0; i < V; i++) {
    color[i] = 0;
  }

  // Check if the graph can be colored with m colors
  if (graphColoring(graph, m, color, 0)) {
    // Print the coloring of the graph
    printSolution(color);
  } else {
    printf("The graph cannot be colored with %d colors\n", m);
  }

  return 0;
}