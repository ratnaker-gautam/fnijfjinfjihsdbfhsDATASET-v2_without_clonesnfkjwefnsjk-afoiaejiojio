//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 6

int graph[MAX_VERTICES][MAX_VERTICES];
int color[MAX_VERTICES];
int vertexCount;
int edgeCount;
int colors;

void initGraph() {
    vertexCount = 0;
    edgeCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = 0;
        }
    }
}

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
    edgeCount++;
}

void printGraph() {
    for (int i = 0; i < vertexCount; i++) {
        for (int j = 0; j < vertexCount; j++) {
            if (graph[i][j] == 1) {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
}

void dfs(int v, int c) {
    color[v] = c;
    for (int i = 0; i < vertexCount; i++) {
        if (graph[v][i] == 1 && color[i] == -1) {
            dfs(i, c);
        }
    }
}

int main() {
    initGraph();
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int u = rand() % MAX_VERTICES;
        int v = rand() % MAX_VERTICES;
        if (u!= v) {
            addEdge(u, v);
        }
    }
    vertexCount = edgeCount;
    printf("Graph:\n");
    printGraph();
    printf("\n");
    colors = 0;
    for (int i = 0; i < vertexCount; i++) {
        if (color[i] == -1) {
            colors++;
            dfs(i, colors);
        }
    }
    printf("Colors used: %d\n", colors);
    return 0;
}