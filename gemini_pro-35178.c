//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int id;
    double value;
} Node;

typedef struct {
    int id;
    int source;
    int target;
    double weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(double value) {
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].value = value;
    num_nodes++;
}

void add_edge(int source, int target, double weight) {
    edges[num_edges].id = num_edges;
    edges[num_edges].source = source;
    edges[num_edges].target = target;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_graph() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %f\n", nodes[i].id, nodes[i].value);
    }
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d: %d -> %d (%f)\n", edges[i].id, edges[i].source, edges[i].target, edges[i].weight);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Add some nodes and edges to the graph
    for (int i = 0; i < 10; i++) {
        add_node(rand() / (double)RAND_MAX);
    }
    for (int i = 0; i < 20; i++) {
        int source = rand() % num_nodes;
        int target = rand() % num_nodes;
        double weight = rand() / (double)RAND_MAX;
        add_edge(source, target, weight);
    }

    // Print the graph
    print_graph();

    return 0;
}