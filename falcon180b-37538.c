//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define INF 9999

struct Edge {
    int dest;
    int weight;
};

void add_edge(struct Edge edges[], int src, int dest, int weight) {
    edges[src].dest = dest;
    edges[src].weight = weight;
}

void dijkstra(int src, struct Edge edges[], int n) {
    int dist[n];
    int visited[n];

    memset(dist, -1, sizeof(dist));
    dist[src] = 0;

    for (int i = 0; i < n - 1; i++) {
        int u = -1;
        int min_dist = INF;

        for (int j = 0; j < n; j++) {
            if (dist[j]!= -1 && dist[j] < min_dist) {
                min_dist = dist[j];
                u = j;
            }
        }

        dist[u] = -1;

        for (int v = 0; v < n; v++) {
            if (edges[u].dest == v && dist[u]!= -1 && dist[u] + edges[u].weight < dist[v]) {
                dist[v] = dist[u] + edges[u].weight;
            }
        }
    }

    printf("Vertex\t Distance from Source\n");
    for (int i = 0; i < n; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main() {
    int n, m;
    printf("Enter the number of nodes and edges: ");
    scanf("%d %d", &n, &m);

    struct Edge edges[m];

    printf("Enter the edges (src dest weight):\n");
    for (int i = 0; i < m; i++) {
        int src, dest, weight;
        scanf("%d %d %d", &src, &dest, &weight);
        add_edge(edges, src, dest, weight);
    }

    int src;
    printf("Enter the source node: ");
    scanf("%d", &src);

    dijkstra(src, edges, n);

    return 0;
}