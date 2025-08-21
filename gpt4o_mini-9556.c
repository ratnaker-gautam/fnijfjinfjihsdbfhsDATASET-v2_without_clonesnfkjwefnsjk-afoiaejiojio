//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_V 50

int G[MAX_V][MAX_V], nV, c[MAX_V];

int min(int x, int y) {
    return (x < y) ? x : y;
}

int isSafe(int v, int col) {
    for (int i = 0; i < nV; i++) {
        if (G[v][i] && c[i] == col) return 0;
    }
    return 1;
}

void graphCol(int v) {
    if (v == nV) return;
    for (int col = 1; col <= nV; col++) {
        if (isSafe(v, col)) {
            c[v] = col;
            graphCol(v + 1);
            if (c[v] == 0) break;
        }
    }
}

void initGraph() {
    nV = 0;
    for (int i = 0; i < MAX_V; i++)
        for (int j = 0; j < MAX_V; j++)
            G[i][j] = 0;
}

void addEdge(int u, int v) {
    G[u][v] = G[v][u] = 1;
}

void printResult() {
    printf("Vertex Color Assignment:\n");
    for (int i = 0; i < nV; i++)
        printf("Vertex %d -> Color %d\n", i + 1, c[i]);
}

int main() {
    initGraph();
    printf("Enter the number of vertices: ");
    scanf("%d", &nV);

    printf("Enter the edges (0 to stop):\n");
    while (1) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u == 0 || v == 0) break;
        addEdge(u - 1, v - 1);
    }

    graphCol(0);
    printResult();
    return 0;
}