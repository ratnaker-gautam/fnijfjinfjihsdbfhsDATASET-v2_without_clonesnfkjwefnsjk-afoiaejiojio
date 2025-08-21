//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 10
#define EDGE_WEIGHT_TYPE int
#define INF 9999

typedef struct Edge {
    int dest;
    EDGE_WEIGHT_TYPE weight;
} Edge;

typedef struct AdjList {
    int n;
    Edge *edge;
} AdjList;

typedef struct Graph {
    int V;
    AdjList *adjList;
} Graph;

void addEdge(Graph *graph, int src, int dest, EDGE_WEIGHT_TYPE weight) {
    AdjList *srcList = &(graph->adjList[src]);
    AdjList *destList = &(graph->adjList[dest]);

    Edge *newEdge = (Edge *)malloc(sizeof(Edge));
    newEdge->dest = dest;
    newEdge->weight = weight;

    srcList->edge = (Edge *)realloc(srcList->edge, sizeof(Edge) * (srcList->n + 1));
    srcList->edge[srcList->n++] = *newEdge;

    if (!destList->edge) {
        destList->edge = (Edge *)calloc(1, sizeof(Edge));
        destList->edge[0].dest = src;
        destList->edge[0].weight = weight;
        destList->n = 1;
    } else {
        int i;
        for (i = 0; i < destList->n; i++) {
            if (destList->edge[i].dest == src) {
                destList->edge[i].weight = weight;
                return;
            }
        }

        destList->edge = (Edge *)realloc(destList->edge, sizeof(Edge) * (destList->n + 1));
        destList->edge[destList->n++] = (Edge){src, weight};
    }
}

void printGraph(Graph *graph) {
    printf("The Enchanted Forest of Connections\n");
    int V = graph->V;
    int i;
    for (i = 0; i < V; i++) {
        printf("\nThe wise tree %d speaks:\n", i);
        printf("My children are:\n");
        int n = graph->adjList[i].n;
        int j;
        for (j = 0; j < n; j++) {
            Edge e = graph->adjList[i].edge[j];
            printf("  %d (%d)\n", e.dest, e.weight);
        }
    }
}

int main() {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->V = 5;
    graph->adjList = (AdjList *)calloc(graph->V, sizeof(AdjList));

    addEdge(graph, 0, 1, 5);
    addEdge(graph, 0, 4, 2);
    addEdge(graph, 1, 2, 3);
    addEdge(graph, 1, 3, 6);
    addEdge(graph, 1, 4, 1);
    addEdge(graph, 2, 3, 7);
    addEdge(graph, 3, 4, 8);

    printGraph(graph);

    free(graph->adjList);
    free(graph);

    return 0;
}