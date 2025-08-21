//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int node1;
    int node2;
    int weight;
} Edge;

typedef struct {
    int num_nodes;
    int num_edges;
    Edge edges[MAX_EDGES];
} Graph;

void add_node(Graph* graph, int node) {
    graph->num_nodes++;
}

void add_edge(Graph* graph, int node1, int node2, int weight) {
    Edge edge = {node1, node2, weight};
    graph->edges[graph->num_edges++] = edge;
}

void print_graph(Graph* graph) {
    printf("Graph:\n");
    for (int i = 0; i < graph->num_nodes; i++) {
        printf("Node %d:\n", i);
        for (int j = 0; j < graph->num_edges; j++) {
            Edge edge = graph->edges[j];
            if (edge.node1 == i || edge.node2 == i) {
                printf("  Edge %d: (%d, %d, %d)\n", j, edge.node1, edge.node2, edge.weight);
            }
        }
    }
}

int main() {
    Graph graph = {0, 0};
    add_node(&graph, 1);
    add_node(&graph, 2);
    add_node(&graph, 3);
    add_node(&graph, 4);
    add_edge(&graph, 1, 2, 10);
    add_edge(&graph, 2, 3, 5);
    add_edge(&graph, 3, 4, 15);
    add_edge(&graph, 4, 1, 20);
    print_graph(&graph);
    return 0;
}