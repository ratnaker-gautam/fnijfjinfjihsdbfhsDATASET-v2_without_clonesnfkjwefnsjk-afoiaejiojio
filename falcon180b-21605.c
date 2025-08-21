//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_LABEL_LENGTH 20

typedef struct {
    char label[MAX_LABEL_LENGTH];
    int num_edges;
    int *edges;
} Node;

typedef struct {
    int node1;
    int node2;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char *label) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: too many nodes\n");
        exit(1);
    }
    Node *node = &nodes[num_nodes];
    strcpy(node->label, label);
    node->num_edges = 0;
    node->edges = NULL;
    num_nodes++;
}

void add_edge(int node1, int node2) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: too many edges\n");
        exit(1);
    }
    Edge *edge = &edges[num_edges];
    edge->node1 = node1;
    edge->node2 = node2;
    num_edges++;
}

int find_node(char *label) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].label, label) == 0) {
            return i;
        }
    }
    return -1;
}

void print_graph() {
    printf("Digraph G {\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("node%d [label=\"%s\"];\n", i, nodes[i].label);
    }
    for (int i = 0; i < num_edges; i++) {
        printf("node%d -> node%d;\n", edges[i].node1, edges[i].node2);
    }
    printf("}\n");
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 2);
    add_edge(2, 3);
    print_graph();
    return 0;
}