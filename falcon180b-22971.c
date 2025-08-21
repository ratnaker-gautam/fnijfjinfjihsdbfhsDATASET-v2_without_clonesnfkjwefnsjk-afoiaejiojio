//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <limits.h>
#include <float.h>
#include <complex.h>

#define MAX_NODES 1000
#define MAX_EDGES 5000
#define INF 1000000000

typedef struct {
    int u, v, w;
} Edge;

Edge edges[MAX_EDGES];
int num_edges = 0;

int adj_list[MAX_NODES][MAX_NODES];
int num_nodes = 0;

void add_edge(int u, int v, int w) {
    edges[num_edges] = (Edge) {u, v, w};
    num_edges++;
}

void add_node() {
    num_nodes++;
}

void dijkstra(int start_node) {
    int i, j, u, v, w;
    int dist[MAX_NODES] = {INF};
    int prev[MAX_NODES] = {-1};

    dist[start_node] = 0;

    for (i = 0; i < num_nodes - 1; i++) {
        for (j = 0; j < num_nodes; j++) {
            if (dist[j] > dist[u] + adj_list[u][v]) {
                dist[j] = dist[u] + adj_list[u][v];
                prev[j] = u;
            }
        }
    }

    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < num_nodes; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main() {
    int i, j, u, v, w;

    for (i = 0; i < 5; i++) {
        add_node();
    }

    add_edge(0, 1, 4);
    add_edge(0, 4, 8);
    add_edge(1, 2, 8);
    add_edge(1, 4, 2);
    add_edge(2, 3, 2);
    add_edge(3, 4, 1);

    dijkstra(0);

    return 0;
}