//Gemma-7B DATASET v1.0 Category: Graph representation ; Style: statistical
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_Vertices 100
#define MAX_Edges 1000

typedef struct Edge {
    int src, dst;
    struct Edge* next;
} Edge;

typedef struct Graph {
    int numVertices;
    int numEdges;
    Edge** adjList;
} Graph;

Graph* createGraph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = 0;
    graph->numEdges = 0;
    graph->adjList = NULL;
    return graph;
}

void addEdge(Graph* graph, int src, int dst) {
    Edge* edge = (Edge*)malloc(sizeof(Edge));
    edge->src = src;
    edge->dst = dst;
    edge->next = NULL;

    if (graph->adjList == NULL) {
        graph->adjList = (Edge**)malloc(MAX_Vertices * sizeof(Edge*));
    }

    graph->adjList[src] = edge;
    graph->numEdges++;
}

void traverseGraph(Graph* graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        Edge* edge = graph->adjList[i];
        while (edge) {
            printf("(%d, %d) ", edge->src, edge->dst);
            edge = edge->next;
        }
        printf("\n");
    }
}

int main() {
    Graph* graph = createGraph();
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 2);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 4);

    traverseGraph(graph);

    return 0;
}