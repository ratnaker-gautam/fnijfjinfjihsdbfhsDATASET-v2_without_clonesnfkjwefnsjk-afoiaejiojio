//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void topological_mapping(int **graph, int num_vertices) {
  int i, j, degree[num_vertices], visited[num_vertices], order[num_vertices];
  for (i = 0; i < num_vertices; i++) {
    degree[i] = 0;
    visited[i] = 0;
  }

  for (i = 0; i < num_vertices; i++) {
    for (j = 0; j < num_vertices; j++) {
      if (graph[i][j] != 0) {
        degree[i]++;
      }
    }
  }

  topological_sorting(degree, visited, order, num_vertices);

  for (i = 0; i < num_vertices; i++) {
    printf("%d ", order[i]);
  }
  printf("\n");
}

void topological_sorting(int *degree, int *visited, int *order, int num_vertices) {
  int i, low, high, count = 0, stack[num_vertices];

  for (i = 0; i < num_vertices; i++) {
    if (degree[i] == 0 && visited[i] == 0) {
      low = high = i;
      visited[i] = 1;
      stack[count++] = i;

      while (low != high) {
        int current = stack[high];
        degree[current]--;
        if (degree[current] == 0 && visited[current] == 0) {
          high--;
          visited[current] = 1;
          stack[count++] = current;
        } else {
          low++;
        }
      }
    }
  }

  for (i = 0; i < num_vertices; i++) {
    order[i] = stack[i];
  }
}

int main() {
  int num_vertices = 5;
  int **graph = (int **)malloc(num_vertices * sizeof(int *));
  for (int i = 0; i < num_vertices; i++) {
    graph[i] = (int *)malloc(num_vertices * sizeof(int));
  }

  graph[0][1] = graph[0][2] = graph[1][2] = graph[2][3] = graph[2][4] = 1;

  topological_mapping(graph, num_vertices);

  free(graph);

  return 0;
}