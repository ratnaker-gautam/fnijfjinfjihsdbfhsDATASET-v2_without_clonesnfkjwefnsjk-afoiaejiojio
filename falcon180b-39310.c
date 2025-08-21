//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
    int connected[MAX_NODES];
    int num_connected;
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
    nodes[num_nodes].id = num_nodes;
    strcpy(nodes[num_nodes].name, name);
    num_nodes++;
}

void add_edge(int from, int to, int weight) {
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_node(int id) {
    printf("Node %d: %s\n", id, nodes[id].name);
}

void print_edge(int id) {
    printf("Edge %d: %d -> %d (Weight: %d)\n", id, edges[id].from, edges[id].to, edges[id].weight);
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        print_node(i);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        print_edge(i);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");

    add_edge(0, 1, 10);
    add_edge(0, 2, 5);
    add_edge(1, 2, 2);
    add_edge(2, 3, 8);

    print_nodes();
    print_edges();

    return 0;
}