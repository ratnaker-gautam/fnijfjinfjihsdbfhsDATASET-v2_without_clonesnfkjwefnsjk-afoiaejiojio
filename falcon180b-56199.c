//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
} Node;

typedef struct {
    int src_id;
    int dest_id;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

int get_node_id(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].id;
        }
    }
    add_node(name);
    return num_nodes - 1;
}

void add_edge(int src_id, int dest_id, int weight) {
    edges[num_edges].src_id = src_id;
    edges[num_edges].dest_id = dest_id;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i, nodes[i].name);
    }
    printf("\nEdges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d, %d) weight: %d\n", i, edges[i].src_id, edges[i].dest_id, edges[i].weight);
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");

    add_edge(0, 1, 5);
    add_edge(0, 2, 2);
    add_edge(1, 2, 3);
    add_edge(2, 0, 4);
    add_edge(2, 3, 1);

    print_graph();

    return 0;
}