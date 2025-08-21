//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define INF 9999

int adj_matrix[MAX_NODES][MAX_NODES];
int n_nodes, n_edges;

void init_graph() {
    n_nodes = 0;
    n_edges = 0;
    memset(adj_matrix, 0, sizeof(adj_matrix));
}

void add_node() {
    n_nodes++;
    int i, j;
    for (i = 0; i < n_nodes - 1; i++) {
        for (j = 0; j < n_nodes - 1; j++) {
            adj_matrix[i][j] = INF;
        }
    }
}

void add_edge(int u, int v, int w) {
    adj_matrix[u][v] = w;
    adj_matrix[v][u] = w;
    n_edges++;
}

void print_graph() {
    int i, j;
    for (i = 0; i < n_nodes; i++) {
        for (j = 0; j < n_nodes; j++) {
            if (adj_matrix[i][j]!= INF) {
                printf("%d ", adj_matrix[i][j]);
            } else {
                printf("INF ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_graph();
    add_node();
    add_node();
    add_edge(0, 1, 5);
    add_edge(1, 0, 5);
    add_edge(0, 1, 10);
    add_edge(1, 0, 10);
    print_graph();
    return 0;
}