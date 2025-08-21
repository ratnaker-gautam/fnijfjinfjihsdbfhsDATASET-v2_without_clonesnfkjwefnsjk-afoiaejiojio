//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF INT_MAX

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

typedef struct {
    int num_edges;
    Edge edges[MAX_EDGES];
} Graph;

Graph create_graph(int n) {
    Graph g = {0};
    int i;
    for (i = 0; i < n; i++) {
        int j;
        for (j = i + 1; j < n; j++) {
            int weight = rand() % 100;
            Edge e = {i, j, weight};
            add_edge(&g, e);
        }
    }
    return g;
}

void add_edge(Graph *g, Edge e) {
    if (g->num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        exit(1);
    }
    g->edges[g->num_edges++] = e;
}

void dijkstra(Graph g, int start, int end) {
    int n = g.num_edges;
    int dist[n];
    int prev[n];
    int i, u, v;

    for (i = 0; i < n; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }

    dist[start] = 0;

    for (i = 0; i < n - 1; i++) {
        for (u = 0; u < n; u++) {
            for (v = 0; v < n; v++) {
                if (dist[u]!= INF && dist[u] + g.edges[v].weight < dist[v]) {
                    dist[v] = dist[u] + g.edges[v].weight;
                    prev[v] = u;
                }
            }
        }
    }

    printf("Shortest path from %d to %d:\n", start, end);
    int path[n];
    int k = end;
    while (k!= -1) {
        path[--n] = k;
        k = prev[k];
    }
    for (i = 0; i < n; i++) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Graph g = create_graph(10);
    dijkstra(g, 0, 9);
    return 0;
}