//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The number of nodes in the graph.
#define N 5

// The number of colors.
#define K 3

// The graph is represented as an adjacency matrix.
int adj[N][N];

// The color of each node.
int color[N];

// A function to check if the graph is k-colorable.
bool is_k_colorable(int k) {
  // Initialize the color of each node to -1.
  for (int i = 0; i < N; i++) {
    color[i] = -1;
  }

  // Try to color the graph using k colors.
  for (int i = 0; i < N; i++) {
    if (color[i] == -1) {
      // Try all possible colors for node i.
      for (int j = 0; j < k; j++) {
        // Check if color j is valid for node i.
        bool valid = true;
        for (int l = 0; l < N; l++) {
          if (adj[i][l] == 1 && color[l] == j) {
            valid = false;
            break;
          }
        }

        // If color j is valid, assign it to node i.
        if (valid) {
          color[i] = j;
          break;
        }
      }

      // If no valid color was found for node i, then the graph is not k-colorable.
      if (color[i] == -1) {
        return false;
      }
    }
  }

  // If all nodes have been colored, then the graph is k-colorable.
  return true;
}

// A function to print the coloring of the graph.
void print_coloring() {
  for (int i = 0; i < N; i++) {
    printf("Node %d: color %d\n", i, color[i]);
  }
}

int main() {
  // Initialize the adjacency matrix.
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      adj[i][j] = 0;
    }
  }

  // Add edges to the graph.
  adj[0][1] = 1;
  adj[0][2] = 1;
  adj[1][2] = 1;
  adj[1][3] = 1;
  adj[2][3] = 1;
  adj[2][4] = 1;
  adj[3][4] = 1;

  // Check if the graph is 3-colorable.
  if (is_k_colorable(3)) {
    printf("The graph is 3-colorable.\n");
    print_coloring();
  } else {
    printf("The graph is not 3-colorable.\n");
  }

  return 0;
}