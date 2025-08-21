//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_COLORS 7

typedef struct {
    int node;
    int color;
} Edge;

int num_nodes;
int num_edges;
Edge edges[MAX_EDGES];
int colors[MAX_NODES];
int num_colors;

void init_graph() {
    srand(time(NULL));
    num_nodes = rand() % MAX_NODES + 2;
    num_edges = rand() % MAX_EDGES + 1;
    printf("Number of nodes: %d\n", num_nodes);
    printf("Number of edges: %d\n", num_edges);
    for (int i = 0; i < num_nodes; i++) {
        colors[i] = rand() % MAX_COLORS + 1;
    }
    printf("Initial colors:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %d\n", i, colors[i]);
    }
}

bool is_valid_color(int node, int color) {
    for (int i = 0; i < node; i++) {
        if (colors[i] == color) {
            return false;
        }
    }
    return true;
}

void add_edge(int node1, int node2) {
    Edge edge;
    edge.node = node2;
    edge.color = colors[node1];
    for (int i = 0; i < num_edges; i++) {
        if (edges[i].node == node2) {
            edges[i].color = edge.color;
            return;
        }
    }
    edges[num_edges].node = node2;
    edges[num_edges].color = edge.color;
    num_edges++;
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: ", i);
        for (int j = 0; j < num_nodes; j++) {
            if (i == j) {
                printf("X ");
            } else if (is_valid_color(i, colors[j])) {
                printf("%d ", colors[j]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_graph();
    print_graph();
    return 0;
}