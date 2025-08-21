//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    char name[20];
    int id;
    bool visited;
} Node;

typedef struct {
    int source;
    int destination;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes, num_edges;

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_edge(int source, int destination) {
    edges[num_edges].source = source;
    edges[num_edges].destination = destination;
    num_edges++;
}

void DFS(int node_id) {
    Node *node = &nodes[node_id];
    if (node->visited) return;
    node->visited = true;

    printf("%s ", node->name);

    for (int i = 0; i < num_edges; i++) {
        if (edges[i].source == node_id) {
            DFS(edges[i].destination);
        }
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_node("E");

    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3);
    add_edge(2, 4);

    DFS(0);

    return 0;
}