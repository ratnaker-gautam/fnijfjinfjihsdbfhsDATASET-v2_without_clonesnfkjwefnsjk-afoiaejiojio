//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 0x3f3f3f3f

typedef struct {
    int id;
    char name[50];
    int degree;
} Node;

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].degree = 0;
    num_nodes++;
}

void add_edge(int u, int v, int weight) {
    edges[num_edges].u = u;
    edges[num_edges].v = v;
    edges[num_edges].weight = weight;
    num_edges++;
}

int find_node(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    // Initialize nodes
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_node(4, "Node 4");

    // Add edges
    add_edge(1, 2, 10);
    add_edge(1, 3, 5);
    add_edge(2, 3, 15);
    add_edge(2, 4, 20);
    add_edge(3, 4, 25);

    // Print adjacency matrix
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            if (i == j) {
                printf("%d ", INF);
            } else if (i > j) {
                printf("%d ", INF);
            } else {
                int edge_index = -1;
                for (int k = 0; k < num_edges; k++) {
                    if (edges[k].u == i && edges[k].v == j) {
                        edge_index = k;
                        break;
                    }
                }
                if (edge_index!= -1) {
                    printf("%d ", edges[edge_index].weight);
                } else {
                    printf("%d ", INF);
                }
            }
        }
        printf("\n");
    }

    return 0;
}