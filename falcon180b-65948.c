//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_NAME_LEN 20
#define MAX_VALUE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

int num_nodes = 0;
int num_edges = 0;
Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void add_node(char* name, char* value) {
    num_nodes++;
    strcpy(nodes[num_nodes-1].name, name);
    strcpy(nodes[num_nodes-1].value, value);
}

void add_edge(int from, int to, int weight) {
    num_edges++;
    edges[num_edges-1].from = from;
    edges[num_edges-1].to = to;
    edges[num_edges-1].weight = weight;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%s (%s)\n", nodes[i].name, nodes[i].value);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%s -> %s (weight: %d)\n", nodes[edges[i].from].name, nodes[edges[i].to].name, edges[i].weight);
    }
}

void main() {
    add_node("A", "10");
    add_node("B", "20");
    add_node("C", "30");
    add_node("D", "40");
    add_node("E", "50");
    add_node("F", "60");

    add_edge(0, 1, 5);
    add_edge(0, 2, 10);
    add_edge(1, 3, 15);
    add_edge(2, 3, 20);
    add_edge(3, 4, 25);
    add_edge(4, 5, 30);

    print_nodes();
    print_edges();
}