//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct {
    int node;
    int weight;
} Edge;

Edge edges[MAX_EDGES];
int num_edges;

void add_edge(int node1, int node2, int weight) {
    edges[num_edges].node = node2;
    edges[num_edges].weight = weight;
    num_edges++;
}

void add_nodes() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        add_edge(0, i, rand() % 100);
    }
}

void dijkstra(int start_node) {
    int i, j, min_distance = INT_MAX, u;
    int distance[MAX_NODES];
    int visited[MAX_NODES];

    for (i = 0; i < MAX_NODES; i++) {
        distance[i] = INT_MAX;
        visited[i] = 0;
    }

    distance[start_node] = 0;

    for (i = 1; i < MAX_NODES; i++) {
        min_distance = INT_MAX;
        u = -1;

        for (j = 0; j < MAX_NODES; j++) {
            if (!visited[j] && distance[j] <= min_distance) {
                min_distance = distance[j];
                u = j;
            }
        }

        visited[u] = 1;

        for (j = 0; j < num_edges; j++) {
            if (edges[j].node == u) {
                int v = edges[j].node;
                int weight = edges[j].weight;

                if (distance[u]!= INT_MAX && (distance[u] + weight) < distance[v]) {
                    distance[v] = distance[u] + weight;
                }
            }
        }
    }

    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < MAX_NODES; i++) {
        printf("%d \t %d\n", i, distance[i]);
    }
}

int main() {
    srand(time(NULL));
    add_nodes();
    dijkstra(0);
    return 0;
}