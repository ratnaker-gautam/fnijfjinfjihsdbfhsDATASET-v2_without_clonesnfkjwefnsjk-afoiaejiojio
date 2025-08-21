//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define N 4

int main() {
  int graph[N][N] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
  };

  int colors[N];
  for (int i = 0; i < N; i++) {
    colors[i] = -1;
  }

  int available_colors[N];
  for (int i = 0; i < N; i++) {
    available_colors[i] = 1;
  }

  int min_color = 0;

  for (int i = 0; i < N; i++) {
    int u = -1;

    for (int j = 0; j < N; j++) {
      if (colors[j] == -1) {
        u = j;
        break;
      }
    }

    if (u == -1) {
      break;
    }

    for (int j = 0; j < N; j++) {
      if (graph[u][j] == 1 && colors[j] != -1) {
        available_colors[colors[j]] = 0;
      }
    }

    int color = -1;
    for (int j = 0; j < N; j++) {
      if (available_colors[j] == 1) {
        color = j;
        break;
      }
    }

    if (color == -1) {
      min_color++;

      for (int j = 0; j < N; j++) {
        available_colors[j] = 1;
      }

      for (int j = 0; j < N; j++) {
        if (graph[u][j] == 1 && colors[j] != -1) {
          available_colors[colors[j]] = 0;
        }
      }

      color = -1;
      for (int j = 0; j < N; j++) {
        if (available_colors[j] == 1) {
          color = j;
          break;
        }
      }
    }

    colors[u] = color;
    for (int j = 0; j < N; j++) {
      available_colors[j] = 1;
    }
  }

  printf("Minimum number of colors: %d\n", min_color + 1);
  for (int i = 0; i < N; i++) {
    printf("Vertex %d: Color %d\n", i, colors[i] + 1);
  }

  return 0;
}