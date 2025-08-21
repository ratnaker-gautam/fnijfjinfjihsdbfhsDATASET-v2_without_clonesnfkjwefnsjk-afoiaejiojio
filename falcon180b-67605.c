//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define INF 999999

int graph[MAX_NODES][MAX_NODES]; //Adjacency matrix
int node_count;

void add_edge(int u, int v, int weight) {
    graph[u][v] = weight;
    graph[v][u] = weight;
}

void dijkstra(int start_node) {
    int dist[MAX_NODES];
    int visited[MAX_NODES];

    for (int i = 0; i < node_count; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[start_node] = 0;

    for (int i = 0; i < node_count - 1; i++) {
        int u = -1;
        int min_dist = INF;

        for (int j = 0; j < node_count; j++) {
            if (!visited[j] && dist[j] < min_dist) {
                min_dist = dist[j];
                u = j;
            }
        }

        visited[u] = 1;

        for (int v = 0; v < node_count; v++) {
            if (graph[u][v]!= INF &&!visited[v]) {
                int new_dist = dist[u] + graph[u][v];

                if (new_dist < dist[v]) {
                    dist[v] = new_dist;
                }
            }
        }
    }

    printf("Node\tDistance from Source\n");
    for (int i = 0; i < node_count; i++) {
        printf("%d\t%d\n", i, dist[i]);
    }
}

int main() {
    node_count = 6;

    add_edge(0, 1, 4);
    add_edge(0, 2, 2);
    add_edge(1, 2, 5);
    add_edge(1, 3, 10);
    add_edge(2, 4, 3);
    add_edge(2, 5, 1);

    dijkstra(0);

    return 0;
}