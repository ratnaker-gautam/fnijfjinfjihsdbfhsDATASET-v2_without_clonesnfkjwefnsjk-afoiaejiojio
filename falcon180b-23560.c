//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

int n, m, k;
int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];
int colorCount;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = 0; j < MAX_NODES; j++) {
            graph[i][j] = 0;
        }
        colors[i] = 0;
    }
    colorCount = 0;
}

void readGraph() {
    printf("Enter the number of nodes: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        int u, v;
        printf("Enter the two nodes connected by edge %d: ", i + 1);
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
}

int isSafe(int node, int color) {
    for (int i = 0; i < n; i++) {
        if (graph[node][i] == 1 && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

void colorNode(int node, int color) {
    colors[node] = color;
    colorCount++;
}

void printSolution() {
    printf("Solution:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int main() {
    init();
    readGraph();
    int node = 0;
    while (colorCount < n) {
        int color = rand() % MAX_COLORS;
        if (isSafe(node, color)) {
            colorNode(node, color);
            colorCount++;
        }
    }
    printSolution();
    return 0;
}