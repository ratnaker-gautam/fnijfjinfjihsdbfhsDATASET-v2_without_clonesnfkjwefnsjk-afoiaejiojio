//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>

#define NUM_COLORS 5

int main() {
  int num_nodes, num_edges;
  scanf("%d %d", &num_nodes, &num_edges);

  int adj_matrix[num_nodes][num_nodes];
  for (int i = 0; i < num_nodes; i++) {
    for (int j = 0; j < num_nodes; j++) {
      adj_matrix[i][j] = 0;
    }
  }

  for (int i = 0; i < num_edges; i++) {
    int u, v;
    scanf("%d %d", &u, &v);
    adj_matrix[u][v] = 1;
    adj_matrix[v][u] = 1;
  }

  int colors[num_nodes];
  for (int i = 0; i < num_nodes; i++) {
    colors[i] = -1;
  }

  int possible_colors[num_nodes][NUM_COLORS];
  for (int i = 0; i < num_nodes; i++) {
    for (int j = 0; j < NUM_COLORS; j++) {
      possible_colors[i][j] = 1;
    }
  }

  for (int i = 0; i < num_nodes; i++) {
    if (colors[i] == -1) {
      for (int j = 0; j < NUM_COLORS; j++) {
        if (possible_colors[i][j] == 1) {
          colors[i] = j;
          for (int k = 0; k < num_nodes; k++) {
            if (adj_matrix[i][k] == 1) {
              possible_colors[k][j] = 0;
            }
          }
          break;
        }
      }
    }
  }

  for (int i = 0; i < num_nodes; i++) {
    printf("%d ", colors[i]);
  }
  printf("\n");

  return 0;
}