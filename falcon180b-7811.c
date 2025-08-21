//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 1000000

typedef struct {
    int id;
    int x, y;
} Node;

typedef struct {
    int u, v, w;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int n, m, start, end;
int dist[MAX_NODES];
int parent[MAX_NODES];

void init() {
    n = 0;
    m = 0;
    start = 0;
    end = 0;
    memset(nodes, 0, sizeof(nodes));
    memset(edges, 0, sizeof(edges));
    memset(dist, INF, sizeof(dist));
    memset(parent, -1, sizeof(parent));
}

void addNode(int id, int x, int y) {
    nodes[n].id = id;
    nodes[n].x = x;
    nodes[n].y = y;
    n++;
}

void addEdge(int u, int v, int w) {
    edges[m].u = u;
    edges[m].v = v;
    edges[m].w = w;
    m++;
}

int heuristic(int a, int b) {
    return abs(a - b);
}

void dijkstra(int start, int end) {
    int i, u, v;
    for (i = 0; i < n; i++) {
        dist[i] = heuristic(nodes[i].x, nodes[start].x) + heuristic(nodes[i].y, nodes[start].y);
        parent[i] = -1;
    }
    dist[start] = 0;
    for (i = 0; i < n - 1; i++) {
        for (u = 0; u < n; u++) {
            for (v = 0; v < n; v++) {
                if (dist[u]!= INF && dist[u] + edges[m - 1].w < dist[v]) {
                    dist[v] = dist[u] + edges[m - 1].w;
                    parent[v] = u;
                }
            }
        }
    }
    printf("Path: ");
    int path = end;
    while (path!= -1) {
        printf("%d ", path);
        path = parent[path];
    }
    printf("\n");
}

int main() {
    init();
    addNode(0, 0, 0);
    addNode(1, 10, 0);
    addNode(2, 20, 0);
    addNode(3, 0, 10);
    addNode(4, 10, 10);
    addNode(5, 20, 10);
    addNode(6, 0, 20);
    addNode(7, 10, 20);
    addNode(8, 20, 20);
    addEdge(0, 1, 5);
    addEdge(0, 3, 10);
    addEdge(1, 2, 5);
    addEdge(1, 4, 5);
    addEdge(2, 5, 5);
    addEdge(2, 6, 10);
    addEdge(3, 4, 10);
    addEdge(4, 5, 5);
    addEdge(4, 7, 10);
    addEdge(5, 6, 5);
    addEdge(5, 8, 5);
    addEdge(6, 7, 10);
    addEdge(7, 8, 5);
    start = 0;
    end = 8;
    dijkstra(start, end);
    return 0;
}