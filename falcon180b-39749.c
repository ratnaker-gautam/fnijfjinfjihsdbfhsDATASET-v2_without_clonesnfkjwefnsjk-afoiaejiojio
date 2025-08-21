//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 999999

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Edge edges[MAX_EDGES];
int nEdges;

int dist[MAX_NODES];
int prev[MAX_NODES];

void initGraph() {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        for (j = 0; j < MAX_NODES; j++) {
            if (i == j) {
                dist[i] = 0;
            } else {
                dist[i] = INF;
            }
        }
    }
}

void readEdges() {
    int i;
    printf("Enter the number of edges: ");
    scanf("%d", &nEdges);
    for (i = 0; i < nEdges; i++) {
        printf("Enter edge %d (from to weight): ", i+1);
        scanf("%d%d%d", &edges[i].from, &edges[i].to, &edges[i].weight);
    }
}

void dijkstra(int start) {
    int i, u, v;
    int minDist = INF;
    int minIndex;

    for (i = 0; i < MAX_NODES; i++) {
        if (i == start) {
            dist[i] = 0;
        }
    }

    for (i = 1; i < MAX_NODES; i++) {
        minDist = INF;
        minIndex = -1;
        for (u = 0; u < MAX_NODES; u++) {
            if (dist[u]!= INF && dist[u] + edges[i].weight < minDist) {
                minDist = dist[u] + edges[i].weight;
                minIndex = u;
            }
        }
        dist[minIndex] = minDist;
    }
}

void printPath(int end) {
    int v = end;
    while (v!= -1) {
        printf("%d ", v);
        v = prev[v];
    }
}

int main() {
    int i, start, end;

    srand(time(NULL));

    initGraph();

    readEdges();

    printf("Enter the starting node: ");
    scanf("%d", &start);

    dijkstra(start);

    printf("Enter the ending node: ");
    scanf("%d", &end);

    printPath(end);

    return 0;
}