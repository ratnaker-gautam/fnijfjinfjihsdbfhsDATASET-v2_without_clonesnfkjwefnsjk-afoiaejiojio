//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Alan Turing
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// Number of nodes in the graph
#define N 4

// Graph represented as an adjacency matrix
int graph[N][N] = {
  { 0, 1, 0, 1 },
  { 1, 0, 1, 0 },
  { 0, 1, 0, 1 },
  { 1, 0, 1, 0 }
};

// Colors
#define RED 1
#define GREEN 2
#define BLUE 3

// Color assigned to each node
int color[N];

// Check if a node can be colored with a given color
bool canColor(int node, int col) {
  for (int i = 0; i < N; i++) {
    if (graph[node][i] && color[i] == col) {
      return false;
    }
  }
  return true;
}

// Color the graph using backtracking
bool colorGraph(int node) {
  // If all nodes have been colored, return true
  if (node == N) {
    return true;
  }

  // Try all possible colors for the current node
  for (int col = 1; col <= 3; col++) {
    if (canColor(node, col)) {
      color[node] = col;

      // Recursively color the remaining nodes
      if (colorGraph(node + 1)) {
        return true;
      }

      // If the remaining nodes cannot be colored, reset the color of the current node
      color[node] = 0;
    }
  }

  // If no color can be assigned to the current node, return false
  return false;
}

// Print the colored graph
void printSolution() {
  for (int i = 0; i < N; i++) {
    printf("Node %d is colored %d\n", i, color[i]);
  }
}

int main() {
  if (colorGraph(0)) {
    printSolution();
  } else {
    printf("Graph cannot be colored");
  }

  return 0;
}