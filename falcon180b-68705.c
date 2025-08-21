//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define NODE_NAME_LEN 20

typedef struct node {
    char name[NODE_NAME_LEN];
    int id;
    int degree;
    int visited;
} Node;

typedef struct edge {
    int src;
    int dest;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        exit(1);
    }

    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].degree = 0;
    nodes[num_nodes].visited = 0;

    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        exit(1);
    }

    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;

    nodes[src].degree++;
    nodes[dest].degree++;

    num_edges++;
}

void print_node(Node* node) {
    printf("Node %d: %s\n", node->id, node->name);
}

void print_edge(Edge* edge) {
    printf("Edge %d: %d -> %d (%d)\n", edge->src, edge->dest, edge->weight);
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        print_node(&nodes[i]);
    }

    for (int i = 0; i < num_edges; i++) {
        print_edge(&edges[i]);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_edge(0, 1, 2);
    add_edge(1, 2, 3);
    add_edge(2, 3, 4);
    add_edge(3, 0, 5);

    print_graph();

    return 0;
}