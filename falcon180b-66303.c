//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define INF INT_MAX
#define V 8

typedef struct {
    int u, v, w;
} Edge;

Edge graph[V][V];
int dist[V];

void addEdge(int u, int v, int w) {
    graph[u][v] = (Edge){u, v, w};
}

void dijkstra(int start) {
    int i, j, k;
    for (i = 0; i < V; i++) {
        dist[i] = INF;
    }
    dist[start] = 0;
    for (i = 0; i < V - 1; i++) {
        for (j = 0; j < V; j++) {
            for (k = 0; k < V; k++) {
                if (dist[j]!= INF && dist[j] + graph[j][k].w < dist[k]) {
                    dist[k] = dist[j] + graph[j][k].w;
                }
            }
        }
    }
}

int main() {
    int i, j, w;
    srand(time(NULL));
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (i!= j) {
                w = rand() % 100;
                addEdge(i, j, w);
                addEdge(j, i, w);
            }
        }
    }
    int start = rand() % V;
    dijkstra(start);
    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < V; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
    return 0;
}