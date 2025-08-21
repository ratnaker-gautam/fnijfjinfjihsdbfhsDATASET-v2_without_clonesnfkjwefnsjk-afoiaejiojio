//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];
int numColors;

void initGraph() {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        for (j = 0; j < MAX_NODES; j++) {
            graph[i][j] = 0;
        }
    }
}

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

int dfs(int node, int color) {
    colors[node] = color;
    numColors++;

    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (graph[node][i] && colors[i] == -1) {
            if (!dfs(i, color)) {
                return 0;
            }
        } else if (graph[node][i] && colors[i]!= color && colors[i]!= -1) {
            return 0;
        }
    }

    return 1;
}

int main() {
    int i, j;
    srand(time(NULL));

    initGraph();

    int numNodes = rand() % MAX_NODES + 1;
    int numEdges = rand() % (numNodes * (numNodes - 1) / 2) + 1;

    printf("Number of nodes: %d\n", numNodes);
    printf("Number of edges: %d\n", numEdges);

    for (i = 0; i < numNodes; i++) {
        for (j = 0; j < i; j++) {
            addEdge(i, j);
        }
    }

    for (i = numNodes - 1; i >= 0; i--) {
        for (j = numNodes - 1; j > i; j--) {
            addEdge(i, j);
        }
    }

    numColors = 0;
    int startNode = rand() % numNodes;
    colors[startNode] = rand() % MAX_COLORS + 1;

    if (!dfs(startNode, colors[startNode])) {
        printf("Graph cannot be colored with %d colors.\n", numColors);
    } else {
        printf("Graph colored with %d colors.\n", numColors);
    }

    return 0;
}