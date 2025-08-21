//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdarg.h>
#include <limits.h>
#include <float.h>
#include <complex.h>

#define MAX_NODES 1000
#define MAX_EDGES 5000

typedef struct {
    int id;
    double x, y;
} Node;

typedef struct {
    int source, target;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(int id, double x, double y) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    nodes[num_nodes].id = id;
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    num_nodes++;
}

void add_edge(int source, int target) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        exit(1);
    }
    edges[num_edges].source = source;
    edges[num_edges].target = target;
    num_edges++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d (%f, %f)\n", nodes[i].id, nodes[i].x, nodes[i].y);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d\n", edges[i].source, edges[i].target);
    }
}

void generate_random_nodes(int num_nodes) {
    srand(time(NULL));
    for (int i = 0; i < num_nodes; i++) {
        add_node(i, rand() % 1000, rand() % 1000);
    }
}

void kruskal() {
    int parent[MAX_NODES];
    memset(parent, -1, sizeof(parent));

    for (int i = 0; i < num_nodes; i++) {
        parent[i] = i;
    }

    int num_sets = num_nodes;

    for (int i = 0; i < num_edges; i++) {
        int source = edges[i].source;
        int target = edges[i].target;

        int set_source = find_set(parent, source);
        int set_target = find_set(parent, target);

        if (set_source!= set_target) {
            parent[set_source] = set_target;
            num_sets--;
        }
    }

    if (num_sets > 1) {
        printf("Not connected.\n");
    }
}

int find_set(int parent[], int node) {
    if (parent[node] == -1) {
        return node;
    } else {
        return find_set(parent, parent[node]);
    }
}

int main() {
    generate_random_nodes(10);
    print_nodes();
    print_edges();
    kruskal();
    return 0;
}