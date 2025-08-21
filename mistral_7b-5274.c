//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: realistic
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define V 6

int graph[V][V];
int color[V];

bool isSafe(int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

void graphColorUtil(int m, int v) {
    int c;

    if (v == m) {
        for (int i = 0; i < m; i++) {
            printf("Vertex %d is colored with color %d\n", i, color[i]);
        }
        printf("Graph Colored Successfully!\n");
        return;
    }

    for (c = 1; c <= m; c++) {
        if (isSafe(v, c)) {
            color[v] = c;
            graphColorUtil(m, v + 1);
        }
    }
}

void graphColor(int m) {
    int i;

    for (i = 0; i < V; i++) {
        color[i] = -1;
    }

    graphColorUtil(m, 0);
}

int main() {
    int i, j;

    // Initialize the graph with edges
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
        graph[i][i] = 0;
    }

    // Add edges
    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[1][2] = 1;
    graph[1][3] = 1;
    graph[2][3] = 1;
    graph[2][4] = 1;
    graph[3][4] = 1;
    graph[3][5] = 1;
    graph[4][5] = 1;

    printf("Number of vertices: %d\n", V);

    graphColor(V);

    return 0;
}