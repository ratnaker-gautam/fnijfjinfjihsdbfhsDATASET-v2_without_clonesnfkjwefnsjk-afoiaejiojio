//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 4

int main() {
  // Create the graph
  int graph[N][N] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
  };

  // Create the colors
  int colors[N] = {0, 1, 2, 3};

  // Color the graph
  bool colored = false;
  while (!colored) {
    // Assign a color to each node
    for (int i = 0; i < N; i++) {
      // Find a color that is not used by any of the node's neighbors
      bool found = false;
      for (int j = 0; j < N; j++) {
        if (graph[i][j] == 1 && colors[i] == colors[j]) {
          found = true;
          break;
        }
      }

      // If a color was found, assign it to the node
      if (!found) {
        colors[i] = (colors[i] + 1) % 4;
      }
    }

    // Check if the graph is colored
    colored = true;
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        if (graph[i][j] == 1 && colors[i] == colors[j]) {
          colored = false;
          break;
        }
      }
    }
  }

  // Print the colored graph
  for (int i = 0; i < N; i++) {
    printf("Node %d: %d\n", i, colors[i]);
  }

  return 0;
}