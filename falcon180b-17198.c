//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
    int degree;
    int *neighbors;
} Node;

typedef struct {
    int src;
    int dest;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(int id, char *name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }

    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].degree = 0;
    nodes[num_nodes].neighbors = NULL;

    num_nodes++;
}

void add_edge(int src, int dest) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        exit(1);
    }

    edges[num_edges].src = src;
    edges[num_edges].dest = dest;

    nodes[src].degree++;
    nodes[dest].degree++;

    num_edges++;
}

void print_node(int id) {
    for (int i = 0; i < num_nodes; i++) {
        if (nodes[i].id == id) {
            printf("ID: %d\nName: %s\nDegree: %d\nNeighbors:", nodes[i].id, nodes[i].name, nodes[i].degree);

            if (nodes[i].neighbors!= NULL) {
                for (int j = 0; j < nodes[i].degree; j++) {
                    printf(" %d", nodes[i].neighbors[j]);
                }
            }

            printf("\n");
            break;
        }
    }
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: ", i);
        print_node(i);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_node(4, "Node 4");

    add_edge(1, 2);
    add_edge(2, 3);
    add_edge(3, 4);

    print_graph();

    return 0;
}