//Falcon-180B DATASET v1.0 Category: Data mining ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 9999

typedef struct {
    int node;
    int weight;
} Edge;

Edge graph[MAX_EDGES];
int nEdges;

void initGraph() {
    for (int i = 0; i < MAX_EDGES; i++) {
        graph[i].node = -1;
        graph[i].weight = -1;
    }
    nEdges = 0;
}

void addEdge(int node1, int node2, int weight) {
    graph[nEdges].node = node2;
    graph[nEdges].weight = weight;
    nEdges++;
}

void printGraph() {
    for (int i = 0; i < nEdges; i++) {
        printf("%d -> %d (%d)\n", i, graph[i].node, graph[i].weight);
    }
}

int main() {
    srand(time(NULL));
    int nNodes = rand() % MAX_NODES + 2;
    initGraph();

    for (int i = 0; i < nNodes; i++) {
        addEdge(i, rand() % nNodes, rand() % 100);
    }

    printf("Graph:\n");
    printGraph();

    return 0;
}