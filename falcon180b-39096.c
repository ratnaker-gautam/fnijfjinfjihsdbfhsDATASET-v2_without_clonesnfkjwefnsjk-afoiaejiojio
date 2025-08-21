//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define INF 9999

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

typedef struct {
    int id;
    int num_edges;
    Edge edges[MAX_EDGES];
} Node;

Node nodes[MAX_NODES];
int num_nodes;

void add_node(int id) {
    num_nodes++;
    nodes[num_nodes - 1].id = id;
    nodes[num_nodes - 1].num_edges = 0;
}

void add_edge(int src, int dest, int weight) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (nodes[i].id == dest) {
            nodes[i].edges[nodes[i].num_edges].src = src;
            nodes[i].edges[nodes[i].num_edges].dest = dest;
            nodes[i].edges[nodes[i].num_edges].weight = weight;
            nodes[i].num_edges++;
            break;
        }
    }
}

void print_node(int id) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (nodes[i].id == id) {
            printf("Node %d:\n", id);
            printf("Edges:\n");
            int j;
            for (j = 0; j < nodes[i].num_edges; j++) {
                printf("(%d, %d, %d)\n", nodes[i].edges[j].src, nodes[i].edges[j].dest, nodes[i].edges[j].weight);
            }
            break;
        }
    }
}

void print_all_nodes() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("Node %d:\n", nodes[i].id);
        printf("Edges:\n");
        int j;
        for (j = 0; j < nodes[i].num_edges; j++) {
            printf("(%d, %d, %d)\n", nodes[i].edges[j].src, nodes[i].edges[j].dest, nodes[i].edges[j].weight);
        }
        printf("\n");
    }
}

int main() {
    add_node(1);
    add_node(2);
    add_node(3);
    add_node(4);
    add_edge(1, 2, 5);
    add_edge(2, 3, 1);
    add_edge(3, 4, 3);
    add_edge(1, 4, 2);
    print_all_nodes();
    return 0;
}