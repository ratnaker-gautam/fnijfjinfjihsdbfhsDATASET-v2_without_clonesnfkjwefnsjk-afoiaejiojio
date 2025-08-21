//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 5000
#define MAX_COLORS 7

int num_nodes, num_edges;
int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];

void init_graph() {
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        for (j = 0; j < num_nodes; j++) {
            graph[i][j] = 0;
        }
    }
}

int check_color(int node, int color) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (colors[i] == color && graph[i][node] == 1) {
            return 0;
        }
    }
    return 1;
}

void color_node(int node, int color) {
    colors[node] = color;
}

void print_colors() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int main() {
    int i, j, k;
    srand(time(NULL));
    num_nodes = rand() % MAX_NODES + 1;
    num_edges = rand() % MAX_EDGES + 1;
    init_graph();
    printf("Number of nodes: %d\n", num_nodes);
    printf("Number of edges: %d\n", num_edges);
    int edge_count = 0;
    while (edge_count < num_edges) {
        i = rand() % num_nodes;
        j = rand() % num_nodes;
        if (i!= j &&!graph[i][j]) {
            graph[i][j] = 1;
            graph[j][i] = 1;
            edge_count++;
        }
    }
    printf("Edges added: %d\n", edge_count);
    int max_color = 0;
    for (i = 0; i < num_nodes; i++) {
        for (j = 0; j < MAX_COLORS; j++) {
            if (check_color(i, j)) {
                color_node(i, j);
                if (j > max_color) {
                    max_color = j;
                }
                break;
            }
        }
    }
    printf("Maximum color used: %d\n", max_color);
    print_colors();
    return 0;
}