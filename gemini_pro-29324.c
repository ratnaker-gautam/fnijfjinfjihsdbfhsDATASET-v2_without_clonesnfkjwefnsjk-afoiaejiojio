//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define N 5

int graph[N][N] = {
  {0, 1, 1, 1, 0},
  {1, 0, 1, 0, 1},
  {1, 1, 0, 1, 1},
  {1, 0, 1, 0, 1},
  {0, 1, 1, 1, 0}
};

int colors[N];

bool is_safe(int v, int color) {
  for (int i = 0; i < N; i++) {
    if (graph[v][i] && colors[i] == color) {
      return false;
    }
  }
  return true;
}

bool graph_coloring(int v) {
  if (v == N) {
    return true;
  }

  for (int color = 1; color <= N; color++) {
    if (is_safe(v, color)) {
      colors[v] = color;
      if (graph_coloring(v + 1)) {
        return true;
      }
      colors[v] = 0;
    }
  }

  return false;
}

int main() {
  if (graph_coloring(0)) {
    printf("Graph can be colored with %d colors\n", N);
    for (int i = 0; i < N; i++) {
      printf("Vertex %d is colored with color %d\n", i, colors[i]);
    }
  } else {
    printf("Graph cannot be colored with %d colors\n", N);
  }
  return 0;
}