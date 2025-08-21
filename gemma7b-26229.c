//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

int main() {
    int n, m, i, j, k, l, graph[MAX][MAX], color[MAX], visited[MAX];
    char str[MAX], str2[MAX], str3[MAX];

    n = m = 0;
    graph[n][m] = 0;
    color[n] = 0;
    visited[n] = 0;

    printf("Enter the number of vertices:");
    scanf("%d", &n);

    printf("Enter the number of edges:");
    scanf("%d", &m);

    for (i = 0; i < m; i++) {
        printf("Enter the pair of vertices connected by the edge:");
        scanf("%d %d", &k, &l);
        graph[k][l] = 1;
    }

    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }

    for (i = 0; i < n; i++) {
        if (visited[i] == 0) {
            DFS(graph, color, visited, i);
        }
    }

    for (i = 0; i < n; i++) {
        printf("The color of vertex %d is %d\n", i, color[i]);
    }

    return 0;
}

void DFS(int **graph, int *color, int *visited, int current) {
    visited[current] = 1;

    for (int i = 0; i < MAX; i++) {
        if (graph[current][i] && visited[i] == 0) {
            DFS(graph, color, visited, i);
            color[current] = color[i] ^ 1;
        }
    }
}