//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000
#define INF 999999
#define EPS 1e-9

typedef struct {
    int id;
    double x, y;
} Node;

typedef struct {
    int u, v;
    double w;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int n, m;
double dist[MAX_NODES];
int prev[MAX_NODES];

void dijkstra(int start) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            if (edges[j].u == start && edges[j].v!= start) {
                if (dist[start] + edges[j].w < dist[edges[j].v]) {
                    dist[edges[j].v] = dist[start] + edges[j].w;
                    prev[edges[j].v] = start;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int num_nodes = rand() % MAX_NODES + 1;
    int num_edges = rand() % MAX_EDGES + 1;

    n = num_nodes;
    m = num_edges;

    for (int i = 0; i < n; i++) {
        nodes[i].id = i;
        nodes[i].x = rand() % 1000;
        nodes[i].y = rand() % 1000;
    }

    for (int i = 0; i < m; i++) {
        int u = rand() % n;
        int v = rand() % n;
        double w = sqrt(pow(nodes[u].x - nodes[v].x, 2) + pow(nodes[u].y - nodes[v].y, 2));
        edges[i].u = u;
        edges[i].v = v;
        edges[i].w = w;
    }

    int start = rand() % n;
    dijkstra(start);

    for (int i = 0; i < n; i++) {
        if (dist[i]!= INF) {
            printf("%d -> %.2f\n", start, dist[i]);
        }
    }

    return 0;
}