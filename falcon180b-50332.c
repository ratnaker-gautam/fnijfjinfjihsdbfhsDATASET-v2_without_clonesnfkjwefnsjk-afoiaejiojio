//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 9999

// Graph representation
int n; // number of nodes
int m; // number of edges
int adj[MAX_NODES][MAX_EDGES]; // adjacency matrix
int dist[MAX_NODES]; // distance array

// Helper functions
void init_graph() {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            adj[i][j] = rand() % 100; // random weight between 0 and 99
        }
    }
}

void dijkstra(int start) {
    int i, u, v;
    for (i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[start] = 0;

    for (i = 0; i < n-1; i++) {
        for (u = 0; u < n; u++) {
            for (v = 0; v < n; v++) {
                if (dist[u]!= INF && dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    n = rand() % MAX_NODES + 2; // number of nodes between 2 and MAX_NODES
    m = rand() % MAX_EDGES + 1; // number of edges between 1 and MAX_EDGES
    init_graph();
    dijkstra(0); // start from node 0

    printf("Shortest distances:\n");
    for (int i = 0; i < n; i++) {
        printf("%d -> %d\n", 0, i);
    }

    return 0;
}