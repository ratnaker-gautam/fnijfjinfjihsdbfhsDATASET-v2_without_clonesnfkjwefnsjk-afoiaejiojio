//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 10
#define MAX_COLORS 10

typedef struct {
    int color;
    int neighbors[MAX_NODES];
} Vertex;

typedef struct {
    Vertex nodes[MAX_NODES];
    int numNodes;
} Graph;

void addEdge(Graph* g, int v1, int v2) {
    g->nodes[v1].neighbors[g->numNodes] = v2;
    g->nodes[v2].neighbors[g->numNodes] = v1;
    g->numNodes++;
}

bool isValid(Graph* g, int node, int color) {
    for (int i = 0; i < g->numNodes; i++) {
        if (g->nodes[i].color == color && g->nodes[i].neighbors[node]!= -1) {
            return false;
        }
    }
    return true;
}

int main() {
    Graph g;
    g.numNodes = 0;

    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 2);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);
    addEdge(&g, 4, 5);
    addEdge(&g, 5, 6);
    addEdge(&g, 6, 7);
    addEdge(&g, 7, 8);
    addEdge(&g, 8, 9);
    addEdge(&g, 9, 0);

    int numColors = 2;
    int colors[MAX_COLORS];

    int color = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        if (g.nodes[i].color == -1) {
            colors[color++] = i;
        }
    }

    int numColorsUsed = 0;
    while (numColorsUsed < numColors) {
        int color = 0;
        for (int i = 0; i < numColorsUsed; i++) {
            if (isValid(&g, colors[i], color)) {
                g.nodes[colors[i]].color = color;
                numColorsUsed++;
            } else {
                color++;
            }
        }
    }

    for (int i = 0; i < g.numNodes; i++) {
        printf("Node %d is colored %d\n", i, g.nodes[i].color);
    }

    return 0;
}