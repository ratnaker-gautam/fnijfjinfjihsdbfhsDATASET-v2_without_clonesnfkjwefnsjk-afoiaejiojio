//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[50];
    int degree;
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

void add_node(int id, char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        return;
    }
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].degree = 0;
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        return;
    }
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    nodes[src-1].degree++;
    nodes[dest-1].degree++;
    num_edges++;
}

void print_node(int i) {
    printf("%d %s (%d)\n", nodes[i].id, nodes[i].name, nodes[i].degree);
}

void print_edge(int i) {
    printf("%d -> %d (%d)\n", edges[i].src, edges[i].dest, edges[i].weight);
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
    add_node(1, "Alice");
    add_node(2, "Bob");
    add_node(3, "Charlie");
    add_node(4, "Dave");
    add_edge(1, 2, 5);
    add_edge(2, 3, 2);
    add_edge(3, 4, 3);
    add_edge(4, 1, 4);
    print_nodes();
    print_edges();
    return 0;
}