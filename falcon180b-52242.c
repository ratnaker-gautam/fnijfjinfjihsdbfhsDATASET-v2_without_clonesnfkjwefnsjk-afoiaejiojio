//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <math.h>
#include <time.h>

#define MAX_V 500
#define MAX_E 1000

typedef struct {
    int v;
    int w;
    int weight;
} Edge;

Edge edges[MAX_E];
int V, E;
int dist[MAX_V];
bool visited[MAX_V];

void init() {
    V = 0;
    E = 0;
    for (int i = 0; i < MAX_V; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
    }
}

void addEdge(int u, int v, int weight) {
    edges[E].v = u;
    edges[E].w = v;
    edges[E].weight = weight;
    E++;
}

void dijkstra(int start) {
    int u, v;
    int minDist = 0;
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
    }
    dist[start] = 0;

    for (int i = 0; i < V - 1; i++) {
        minDist = INT_MAX;
        for (int j = 0; j < V; j++) {
            if (!visited[j] && dist[j] < minDist) {
                u = j;
                minDist = dist[j];
            }
        }
        visited[u] = true;

        for (int j = 0; j < V; j++) {
            if (!visited[j]) {
                v = j;
                int newDist = dist[u] + edges[u * V + v].weight;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                }
            }
        }
    }
}

int main() {
    init();
    addEdge(0, 1, 4);
    addEdge(0, 2, 2);
    addEdge(1, 3, 3);
    addEdge(2, 1, 1);
    addEdge(2, 3, 4);
    addEdge(3, 4, 1);
    dijkstra(0);
    for (int i = 0; i < V; i++) {
        printf("%d ", dist[i]);
    }
    return 0;
}