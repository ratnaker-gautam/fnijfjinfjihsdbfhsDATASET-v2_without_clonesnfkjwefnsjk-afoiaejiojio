//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 6
#define E 9
#define INF INT_MAX

int graph[V][V];
int dist[V];
int parent[V];

void initGraph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
}

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void dijkstra(int src) {
    int i, j, u, v;
    int minDist = 0;
    int minVertex;
    dist[src] = 0;

    for (i = 1; i < V; i++) {
        minDist = INF;
        minVertex = 0;
        for (j = 0; j < V; j++) {
            if (dist[j] <= minDist && graph[j][src] == 1) {
                minDist = dist[j];
                minVertex = j;
            }
        }
        dist[minVertex] = minDist;
        parent[minVertex] = src;
    }
}

void printSolution(int dest) {
    int v = dest;
    printf("Vertex\tDistance from Source\tPath\n");
    printf("-----\t-------------------\t-----\n");
    printf("%d\t\t0\t\t%d\n", v, dest);

    while (v!= -1) {
        v = parent[v];
        printf("%d\t\t%d\t\t%d\n", v, dist[v], v);
    }
}

int main() {
    int i, j;
    int src, dest;

    initGraph();

    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 2);
    addEdge(0, 3);
    addEdge(2, 4);
    addEdge(3, 4);

    src = 0;
    dest = 4;

    dijkstra(src);

    printf("Shortest Path from %d to %d:\n", src, dest);
    printSolution(dest);

    return 0;
}