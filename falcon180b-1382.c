//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 100000

typedef struct {
    char name[20];
    int id;
    int degree;
} Node;

typedef struct {
    int u, v;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes, num_edges;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].degree = 0;
    num_nodes++;
}

int find_node(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    add_node(name);
    return num_nodes - 1;
}

void add_edge(int u, int v) {
    edges[num_edges].u = u;
    edges[num_edges].v = v;
    num_edges++;
    nodes[u].degree++;
    nodes[v].degree++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d %s (%d)\n", i, nodes[i].name, nodes[i].degree);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d\n", edges[i].u, edges[i].v);
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 3);
    print_nodes();
    print_edges();
    return 0;
}