//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000

typedef struct {
    int id;
    char ip[20];
    int port;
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

void add_node(int id, char* ip, int port) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].ip, ip);
    nodes[num_nodes].port = port;
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    for(int i=0; i<num_nodes; i++) {
        printf("%d %s:%d\n", nodes[i].id, nodes[i].ip, nodes[i].port);
    }
}

void print_edges() {
    for(int i=0; i<num_edges; i++) {
        printf("%d -> %d (%d)\n", edges[i].src, edges[i].dest, edges[i].weight);
    }
}

int main() {
    // Add nodes
    add_node(1, "192.168.1.1", 5000);
    add_node(2, "192.168.1.2", 5001);
    add_node(3, "192.168.1.3", 5002);
    add_node(4, "192.168.1.4", 5003);

    // Add edges
    add_edge(1, 2, 10);
    add_edge(2, 3, 20);
    add_edge(3, 4, 30);

    // Print nodes and edges
    printf("Nodes:\n");
    print_nodes();
    printf("\nEdges:\n");
    print_edges();

    return 0;
}