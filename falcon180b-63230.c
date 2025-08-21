//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct node {
    char name[50];
    int id;
} Node;

typedef struct edge {
    int source;
    int destination;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached!\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

int get_node_id(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].id;
        }
    }
    return -1;
}

void add_edge(int source_id, int destination_id) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached!\n");
        exit(1);
    }
    edges[num_edges].source = source_id;
    edges[num_edges].destination = destination_id;
    num_edges++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
}

void print_edges() {
    printf("\nEdges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d\n", edges[i].source, edges[i].destination);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_edge(0, 1);
    add_edge(1, 2);
    print_nodes();
    print_edges();
    return 0;
}