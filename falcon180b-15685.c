//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define INF 1000000

typedef struct {
    int id;
    int x, y;
} Node;

typedef struct {
    int u, v;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int n, m;
int dist[MAX_NODES];
int prev[MAX_NODES];
int path[MAX_NODES];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].x = rand() % 100;
        nodes[i].y = rand() % 100;
    }
    for (int i = 0; i < MAX_EDGES; i++) {
        int u = rand() % n;
        int v = rand() % n;
        int weight = rand() % 100;
        edges[i] = (Edge) {u, v, weight};
    }
}

void dijkstra(int start) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].weight;
            if (dist[u]!= INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
            }
        }
    }
    int curr = start;
    int k = 0;
    path[k++] = curr;
    while (curr!= -1) {
        curr = prev[curr];
        path[k++] = curr;
    }
    k--;
    printf("Shortest path from node %d to node %d:\n", start, prev[start]);
    for (int i = k; i >= 0; i--) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

int main() {
    init();
    int start, end;
    printf("Enter start and end nodes: ");
    scanf("%d %d", &start, &end);
    dijkstra(start);
    return 0;
}