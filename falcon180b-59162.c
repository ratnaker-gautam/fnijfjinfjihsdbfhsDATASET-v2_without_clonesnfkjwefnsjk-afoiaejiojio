//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct {
    int id;
    char name[50];
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

int num_nodes = 0;
Node nodes[MAX_NODES];
int num_edges = 0;
Edge edges[MAX_EDGES];

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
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
    printf("%d %s\n", id, nodes[id].name);
}

void print_edge(int id) {
    printf("%d %d %d\n", edges[id].from, edges[id].to, edges[id].weight);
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
    add_edge(2, 3, 3);
    add_edge(3, 4, 2);
    add_edge(1, 4, 7);
    print_nodes();
    print_edges();
    return 0;
}