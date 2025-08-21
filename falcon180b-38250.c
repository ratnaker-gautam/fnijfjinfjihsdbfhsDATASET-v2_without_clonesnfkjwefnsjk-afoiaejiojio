//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int node;
    int weight;
} Edge;

Edge edges[MAX_EDGES];
int num_edges;

int nodes[MAX_NODES];
int num_nodes;

int distances[MAX_NODES];
int num_distances;

int unvisited_nodes[MAX_NODES];
int num_unvisited_nodes;

void generate_graph() {
    num_nodes = rand() % MAX_NODES + 1;
    num_edges = rand() % MAX_EDGES + 1;

    for (int i = 0; i < num_nodes; i++) {
        nodes[i] = rand() % num_nodes;
    }

    for (int i = 0; i < num_edges; i++) {
        Edge edge;
        edge.node = rand() % num_nodes;
        edge.weight = rand() % num_nodes;
        edges[i] = edge;
    }
}

void dijkstra(int start_node) {
    int i;
    num_distances = num_nodes;
    for (i = 0; i < num_nodes; i++) {
        distances[i] = INT_MAX;
        unvisited_nodes[i] = 1;
    }

    distances[start_node] = 0;

    int min_distance = INT_MAX;
    int u = -1;

    for (i = 0; i < num_nodes - 1; i++) {
        min_distance = INT_MAX;
        u = -1;
        for (int j = 0; j < num_nodes; j++) {
            if (unvisited_nodes[j] == 1 && distances[j] <= min_distance) {
                min_distance = distances[j];
                u = j;
            }
        }

        unvisited_nodes[u] = 0;

        for (int v = 0; v < num_nodes; v++) {
            Edge edge = edges[u * num_nodes + v];
            int new_distance = distances[u] + edge.weight;
            if (new_distance < distances[v]) {
                distances[v] = new_distance;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generate_graph();
    dijkstra(0);

    printf("Shortest distances from node 0:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d ", distances[i]);
    }

    return 0;
}