//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 9
#define INF INT_MAX

int graph[V][V];
int dist[V];
int parent[V];
int color[V];

void bellmanFord(int src, int dest) {
    int i, j;
    for (i = 0; i < V; i++) {
        dist[i] = INF;
        color[i] = -1;
        parent[i] = -1;
    }
    dist[src] = 0;
    for (i = 1; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[j][i]!= INF && dist[j]!= INF && dist[j] + graph[j][i] < dist[i]) {
                dist[i] = dist[j] + graph[j][i];
                color[i] = (color[j] + 1) % 3;
                parent[i] = j;
            }
        }
    }
    for (i = 0; i < V; i++) {
        if (dist[i] == INF) {
            printf("Vertex %d is not reachable from vertex %d\n", i, src);
        } else {
            printf("Vertex %d is reachable from vertex %d with distance %d and color %d\n", i, src, dist[i], color[i]);
        }
    }
}

int main() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (i!= j) {
                graph[i][j] = rand() % 10;
            } else {
                graph[i][j] = 0;
            }
        }
    }
    int src, dest;
    printf("Enter the source vertex: ");
    scanf("%d", &src);
    printf("Enter the destination vertex: ");
    scanf("%d", &dest);
    bellmanFord(src, dest);
    return 0;
}