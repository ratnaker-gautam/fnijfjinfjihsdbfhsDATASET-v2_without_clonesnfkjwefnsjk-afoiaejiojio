//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define INF 1000000000

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

typedef struct {
    int id;
    double x;
    double y;
    double z;
} Node;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(double x, double y, double z) {
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    nodes[num_nodes].z = z;
    num_nodes++;
}

void add_edge(int from, int to, int weight) {
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

int main() {
    srand(time(NULL));

    add_node(0.0, 0.0, 0.0);
    add_node(1.0, 0.0, 0.0);
    add_node(1.0, 1.0, 0.0);
    add_node(0.0, 1.0, 0.0);
    add_node(0.0, 0.0, 1.0);
    add_node(1.0, 0.0, 1.0);
    add_node(1.0, 1.0, 1.0);
    add_node(0.0, 1.0, 1.0);

    add_edge(0, 1, rand() % 100 + 1);
    add_edge(0, 2, rand() % 100 + 1);
    add_edge(1, 3, rand() % 100 + 1);
    add_edge(2, 3, rand() % 100 + 1);
    add_edge(3, 4, rand() % 100 + 1);
    add_edge(4, 5, rand() % 100 + 1);
    add_edge(5, 6, rand() % 100 + 1);
    add_edge(6, 7, rand() % 100 + 1);

    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: (%lf, %lf, %lf)\n", i, nodes[i].x, nodes[i].y, nodes[i].z);
    }

    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: From %d to %d with weight %d\n", i, edges[i].from, edges[i].to, edges[i].weight);
    }

    return 0;
}