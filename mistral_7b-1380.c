//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 50
#define MAX_EDGES 500

typedef struct {
    int src, dest, weight;
} Edge;

typedef struct Graph {
    int V;
    int E;
    Edge *edge;
} Graph;

Graph *createGraph(int V) {
    Graph *graph = (Graph *) malloc(sizeof(Graph));
    graph->V = V;
    graph->E = 0;
    graph->edge = (Edge *) calloc(MAX_EDGES, sizeof(Edge));
    return graph;
}

void addEdge(Graph *graph, int src, int dest, int weight) {
    graph->edge[graph->E].src = src;
    graph->edge[graph->E].dest = dest;
    graph->edge[graph->E].weight = weight;
    graph->E++;
}

void printGraph(Graph *graph) {
    printf("Adjacency Matrix Representation of the Graph:\n");
    for (int i = 0; i < graph->V; i++) {
        printf("%d: ", i);
        for (int j = 0; j < graph->V; j++) {
            int edge_exists = 0;
            for (int k = 0; k < graph->E; k++) {
                if (graph->edge[k].src == i && graph->edge[k].dest == j) {
                    printf("%d ", graph->edge[k].weight);
                    edge_exists = 1;
                    break;
                }
                if (graph->edge[k].src == j && graph->edge[k].dest == i) {
                    printf("%d ", graph->edge[k].weight);
                    edge_exists = 1;
                    break;
                }
            }
            if (!edge_exists)
                printf("0 ");
        }
        printf("\n");
    }
}

void main() {
    int V = 5;
    Graph *graph = createGraph(V);

    addEdge(graph, 0, 1, 4);
    addEdge(graph, 0, 4, 2);
    addEdge(graph, 1, 2, 5);
    addEdge(graph, 1, 3, 3);
    addEdge(graph, 2, 3, 1);
    addEdge(graph, 3, 4, 6);

    printf("Number of Vertices: %d\n", graph->V);
    printf("Number of Edges: %d\n", graph->E);

    printGraph(graph);

    free(graph->edge);
    free(graph);
}