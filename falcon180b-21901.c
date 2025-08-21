//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 100000

typedef struct node {
    int id;
    char name[64];
    int degree;
    int *neighbors;
} Node;

typedef struct edge {
    int src;
    int dest;
    int weight;
} Edge;

int num_nodes, num_edges;
Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void add_node(int id, char *name) {
    Node *node = &nodes[num_nodes++];
    node->id = id;
    strcpy(node->name, name);
    node->degree = 0;
    node->neighbors = NULL;
}

void add_edge(int src, int dest, int weight) {
    Edge *edge = &edges[num_edges++];
    edge->src = src;
    edge->dest = dest;
    edge->weight = weight;
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        Node *node = &nodes[i];
        printf("%d %s (%d neighbors)\n", node->id, node->name, node->degree);
        for (int j = 0; j < node->degree; j++) {
            int neighbor = node->neighbors[j];
            printf("\t%d\n", neighbor);
        }
    }
}

int main() {
    add_node(1, "Kingdom of Arathorn");
    add_node(2, "Realm of Gondor");
    add_node(3, "Elven Forest of Mirkwood");
    add_node(4, "Dwarven Mines of Moria");
    add_node(5, "Dragon Lair of Smaug");

    add_edge(1, 2, 200);
    add_edge(2, 3, 150);
    add_edge(3, 4, 300);
    add_edge(4, 5, 400);

    print_graph();

    return 0;
}