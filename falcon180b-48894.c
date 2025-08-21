//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_EDGES 5000
#define MAX_LINE 1000

typedef struct {
    int id;
    char name[50];
    int connected[MAX_NODES];
    int num_connected;
} Node;

typedef struct {
    int start;
    int end;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].num_connected = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[num_nodes].connected[i] = 0;
    }
    num_nodes++;
}

void add_edge(int start, int end, int weight) {
    edges[num_edges].start = start;
    edges[num_edges].end = end;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_node(int id) {
    printf("Node %d: %s\n", id, nodes[id].name);
    printf("Connected to: ");
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[id].connected[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d (Weight: %d)\n", i, edges[i].start, edges[i].end, edges[i].weight);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_edge(1, 2, 10);
    add_edge(2, 3, 20);
    print_node(1);
    print_node(2);
    print_node(3);
    print_edges();
    return 0;
}