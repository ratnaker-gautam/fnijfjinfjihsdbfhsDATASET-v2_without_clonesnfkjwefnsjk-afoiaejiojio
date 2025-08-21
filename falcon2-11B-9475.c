//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 10

typedef struct {
    int node;
    int weight;
} Edge;

typedef struct {
    int numNodes;
    int numEdges;
    Edge edges[MAX_NODES][MAX_NODES];
} Graph;

Graph createGraph(int numNodes) {
    Graph graph;
    graph.numNodes = numNodes;
    graph.numEdges = 0;
    memset(graph.edges, 0, sizeof(graph.edges));
    return graph;
}

void addEdge(Graph* graph, int node1, int node2, int weight) {
    if (node1 >= 0 && node1 < graph->numNodes && node2 >= 0 && node2 < graph->numNodes) {
        graph->edges[node1][node2].node = node2;
        graph->edges[node1][node2].weight = weight;
        graph->edges[node2][node1].node = node1;
        graph->edges[node2][node1].weight = weight;
        graph->numEdges++;
    }
}

int main() {
    Graph graph = createGraph(3);
    addEdge(&graph, 0, 1, 2);
    addEdge(&graph, 0, 2, 4);
    addEdge(&graph, 1, 2, 3);

    printf("Adjacency Matrix:\n");
    for (int i = 0; i < graph.numNodes; i++) {
        for (int j = 0; j < graph.numNodes; j++) {
            if (i == j) {
                printf(" %d ", 0);
            } else if (graph.edges[i][j].node!= -1) {
                printf(" %d ", graph.edges[i][j].weight);
            } else {
                printf(" 0 ");
            }
        }
        printf("\n");
    }

    return 0;
}