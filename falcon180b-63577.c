//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 9999

typedef struct {
    int id;
    char name[10];
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

void add_edge(int from, int to, int weight) {
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void dijkstra(int start) {
    int dist[MAX_NODES];
    int visited[MAX_NODES];
    int i, u, v;

    for (i = 0; i < num_nodes; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[start] = 0;

    for (i = 0; i < num_nodes - 1; i++) {
        for (u = 0; u < num_nodes; u++) {
            for (v = 0; v < num_nodes; v++) {
                if (dist[u]!= INF && dist[u] + edges[v].weight < dist[v]) {
                    dist[v] = dist[u] + edges[v].weight;
                }
            }
        }
    }

    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < num_nodes; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main() {
    int i, j, from, to, weight;

    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_node("E");

    add_edge(0, 1, 10);
    add_edge(0, 2, 20);
    add_edge(1, 3, 15);
    add_edge(2, 3, 30);
    add_edge(2, 4, 40);

    dijkstra(0);

    return 0;
}