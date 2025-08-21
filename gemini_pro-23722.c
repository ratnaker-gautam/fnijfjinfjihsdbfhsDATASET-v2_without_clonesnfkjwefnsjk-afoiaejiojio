//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define N 4

int graph[N][N] = {
  {0, 1, 1, 1},
  {1, 0, 1, 0},
  {1, 1, 0, 1},
  {1, 0, 1, 0}
};

int color[N];

int is_safe(int v, int c) {
  for (int i = 0; i < N; i++) {
    if (graph[v][i] && color[i] == c) {
      return 0;
    }
  }
  return 1;
}

int color_graph(int v) {
  if (v == N) {
    return 1;
  }

  for (int c = 1; c <= N; c++) {
    if (is_safe(v, c)) {
      color[v] = c;
      if (color_graph(v + 1)) {
        return 1;
      }
      color[v] = 0;
    }
  }
  return 0;
}

int main() {
  if (color_graph(0)) {
    printf("Graph can be colored with %d colors\n", N);
    for (int i = 0; i < N; i++) {
      printf("Vertex %d is colored with %d\n", i, color[i]);
    }
  } else {
    printf("Graph cannot be colored with %d colors\n", N);
  }
  return 0;
}