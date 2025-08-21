//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_VERTICES 100

int graph[MAX_VERTICES][MAX_VERTICES];
int color[MAX_VERTICES];
bool isGraphColorable(int m, int n, int c[]) {
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            if (graph[i][j] == 1 && c[i] == c[j])
                return false;
        }
    }
    return true;
}

void printGraph() {
    printf("Graph is:\n");
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void printColor() {
    printf("Coloring is:\n");
    for (int i = 0; i < MAX_VERTICES; i++) {
        printf("Vertex %d: Color %d\n", i, color[i]);
    }
}

void graphColoring(int m, int n) {
    if (isGraphColorable(m, n, color) == false) {
        printf("Graph is not colorable.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < m; i++)
        color[i] = i;

    int backtrack(int m, int c) {
        if (c > m)
            return 1;

        for (int i = 0; i < m; i++) {
            if (graph[i][c] == 0 && color[i] == -1) {
                color[i] = c;
                if (backtrack(m, c + 1) == 1)
                    return 1;
                color[i] = -1;
            }
        }
        return 0;
    }

    if (backtrack(m, 0) == 1)
        printColor();
    else
        printf("Graph is not colorable.\n");
}

int main() {
    int m, n;
    printf("Enter number of vertices and edges: ");
    scanf("%d%d", &m, &n);

    printf("Enter edges (u, v):\n");
    for (int i = 0; i < n; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        graph[u][v] = graph[v][u] = 1;
    }

    graphColoring(m, n);

    return 0;
}