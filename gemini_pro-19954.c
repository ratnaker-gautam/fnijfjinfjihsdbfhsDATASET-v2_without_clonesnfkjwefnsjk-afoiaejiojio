//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define N 4

int main() {
    int graph[N][N] = {
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0}
    };

    int colors[N];
    for (int i = 0; i < N; i++) {
        colors[i] = -1;
    }

    int available[N];
    for (int i = 0; i < N; i++) {
        available[i] = 1;
    }

    int result = graphColoring(graph, colors, available, 0);

    if (result == 0) {
        printf("No solution exists");
    } else {
        printf("Colors: ");
        for (int i = 0; i < N; i++) {
            printf("%d ", colors[i]);
        }
        printf("\n");
    }

    return 0;
}

int graphColoring(int graph[N][N], int colors[], int available[], int vertex) {
    if (vertex == N) {
        return 1;
    }

    for (int i = 0; i < N; i++) {
        if (isSafe(graph, colors, vertex, i)) {
            colors[vertex] = i;
            available[i] = 0;

            if (graphColoring(graph, colors, available, vertex + 1)) {
                return 1;
            }

            colors[vertex] = -1;
            available[i] = 1;
        }
    }

    return 0;
}

int isSafe(int graph[N][N], int colors[], int vertex, int color) {
    for (int i = 0; i < N; i++) {
        if (graph[vertex][i] && colors[i] == color) {
            return 0;
        }
    }

    return 1;
}