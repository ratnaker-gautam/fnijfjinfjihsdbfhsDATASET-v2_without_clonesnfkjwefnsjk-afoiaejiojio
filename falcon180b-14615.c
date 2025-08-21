//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_NODES 100
#define MAX_COLORS 7
#define MAX_ITERATIONS 1000

int adj_matrix[MAX_NODES][MAX_NODES];
int node_color[MAX_NODES];
int num_nodes;
int num_colors;
int max_color;

void init_graph(int n) {
    num_nodes = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj_matrix[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    adj_matrix[u][v] = 1;
    adj_matrix[v][u] = 1;
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            if (adj_matrix[i][j]) {
                printf("%d ", i + 1);
            }
        }
        printf("\n");
    }
}

void init_colors() {
    num_colors = rand() % MAX_COLORS + 1;
    max_color = num_colors;
    for (int i = 0; i < num_nodes; i++) {
        node_color[i] = rand() % max_color;
    }
}

void print_colors() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d ", node_color[i]);
    }
    printf("\n");
}

void check_conflict(int u, int c) {
    for (int v = 0; v < num_nodes; v++) {
        if (adj_matrix[u][v] && node_color[v] == c) {
            return;
        }
    }
    node_color[u] = c;
}

void color_graph() {
    for (int i = 0; i < num_nodes; i++) {
        check_conflict(i, node_color[i]);
    }
}

int main() {
    srand(time(NULL));
    int n = 5;
    init_graph(n);
    init_colors();
    print_graph();
    print_colors();
    color_graph();
    printf("Graph colored with %d colors:\n", max_color);
    for (int i = 0; i < num_nodes; i++) {
        printf("%d ", node_color[i]);
    }
    printf("\n");
    return 0;
}