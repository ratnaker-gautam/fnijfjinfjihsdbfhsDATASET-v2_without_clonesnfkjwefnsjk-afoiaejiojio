//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_LABEL_LENGTH 20

typedef struct {
    char label[MAX_LABEL_LENGTH];
    int id;
} Node;

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* label) {
    strcpy(nodes[num_nodes].label, label);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

int find_node_id(char* label) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].label, label) == 0) {
            return nodes[i].id;
        }
    }
    return -1;
}

void add_edge(int src_id, int dest_id, int weight) {
    edges[num_edges].src = src_id;
    edges[num_edges].dest = dest_id;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i, nodes[i].label);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d, %d, %d)\n", i, edges[i].src, edges[i].dest, edges[i].weight);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");

    add_edge(0, 1, 5);
    add_edge(1, 2, 10);
    add_edge(2, 3, 15);

    print_nodes();
    print_edges();

    return 0;
}