//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define N 4

// Function to check if it is safe to assign color 'c' to vertex 'v'
int isSafe(int graph[N][N], int v, int c) {
  for (int i = 0; i < N; i++) {
    if (graph[v][i] && c == graph[i][v]) {
      return 0;
    }
  }
  return 1;
}

// A recursive utility function to solve graph coloring problem
int graphColoring(int graph[N][N], int m, int v, int *color) {
  if (v == N) {
    return 1;
  }

  for (int i = 1; i <= m; i++) {
    if (isSafe(graph, v, i)) {
      color[v] = i;

      if (graphColoring(graph, m, v + 1, color)) {
        return 1;
      }

      color[v] = 0;
    }
  }

  return 0;
}

// A utility function to print solution
void printSolution(int color[]) {
  for (int i = 0; i < N; i++) {
    printf("Vertex %d: %d\n", i, color[i]);
  }
}

int main() {
  int graph[N][N] = {{0, 1, 1, 1}, {1, 0, 1, 0}, {1, 1, 0, 1}, {1, 0, 1, 0}};
  int m = 3;
  int color[N];
  for (int i = 0; i < N; i++) {
    color[i] = 0;
  }

  if (graphColoring(graph, m, 0, color)) {
    printSolution(color);
  } else {
    printf("Solution does not exist");
  }
  return 0;
}