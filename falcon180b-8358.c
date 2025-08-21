//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 10

typedef struct {
    int node;
    int color;
} Node;

Node graph[MAX_NODES];
int num_nodes, num_edges;

void init_graph() {
    srand(time(NULL));
    num_nodes = rand() % MAX_NODES + 1;
    num_edges = rand() % num_nodes * (num_nodes - 1) / 2 + 1;

    for (int i = 0; i < num_nodes; i++) {
        graph[i].node = i;
        graph[i].color = rand() % MAX_COLORS;
    }

    for (int i = 0; i < num_edges; i++) {
        int u = rand() % num_nodes;
        int v = rand() % num_nodes;
        while (graph[u].color == graph[v].color) {
            v = rand() % num_nodes;
        }
        graph[u].color = graph[v].color;
    }
}

int is_valid_coloring(int node, int color) {
    for (int i = 0; i < num_nodes; i++) {
        if (graph[i].node!= node && graph[i].color == color) {
            return 0;
        }
    }
    return 1;
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d %d\n", graph[i].node, graph[i].color);
    }
}

int main() {
    init_graph();
    print_graph();

    int colors[MAX_COLORS];
    int num_colors = 0;

    for (int i = 0; i < num_nodes; i++) {
        int found = 0;
        for (int j = 0; j < num_colors; j++) {
            if (is_valid_coloring(i, colors[j])) {
                graph[i].color = colors[j];
                found = 1;
                break;
            }
        }
        if (!found) {
            colors[num_colors++] = graph[i].color;
        }
    }

    printf("\nColoring:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d %d\n", graph[i].node, graph[i].color);
    }

    return 0;
}