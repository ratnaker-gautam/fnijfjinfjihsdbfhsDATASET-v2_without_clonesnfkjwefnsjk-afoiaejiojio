//Code Llama-13B DATASET v1.0 Category: Graph Coloring Problem ; Style: Linus Torvalds
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <stdbool.h>

  #define MAX_NODES 100
  #define MAX_COLORS 10

  typedef struct {
    int id;
    int num_neighbors;
    int neighbors[MAX_NODES];
    int color;
  } Node;

  void print_graph(Node nodes[], int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
      printf("%d:", nodes[i].id);
      for (int j = 0; j < nodes[i].num_neighbors; j++) {
        printf(" %d", nodes[i].neighbors[j]);
      }
      printf("\n");
    }
  }

  void print_colors(Node nodes[], int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
      printf("%d: %d\n", nodes[i].id, nodes[i].color);
    }
  }

  bool is_safe(Node nodes[], int node, int color) {
    for (int i = 0; i < nodes[node].num_neighbors; i++) {
      if (nodes[nodes[node].neighbors[i]].color == color) {
        return false;
      }
    }
    return true;
  }

  void graph_coloring(Node nodes[], int num_nodes, int num_colors) {
    for (int i = 0; i < num_nodes; i++) {
      for (int j = 0; j < num_colors; j++) {
        if (is_safe(nodes, i, j)) {
          nodes[i].color = j;
          break;
        }
      }
    }
  }

  int main() {
    Node nodes[] = {
      {0, 2, {1, 2}, 0},
      {1, 2, {0, 2}, 0},
      {2, 1, {0, 1}, 0}
    };

    int num_nodes = sizeof(nodes) / sizeof(Node);
    int num_colors = 3;

    print_graph(nodes, num_nodes);
    graph_coloring(nodes, num_nodes, num_colors);
    print_colors(nodes, num_nodes);

    return 0;
  }