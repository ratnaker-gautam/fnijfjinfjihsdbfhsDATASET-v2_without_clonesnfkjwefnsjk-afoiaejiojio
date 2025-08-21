//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTEX 100
#define MAX_COLOR 7

int graph[MAX_VERTEX][MAX_VERTEX];
int color[MAX_VERTEX];

int isSafe(int v, int c, int color[], int k) {
    for (int i = 0; i < k; i++) {
        if (color[i] == c || graph[v][i] == 1 && color[i]!= 0)
            return 0;
    }
    return 1;
}

int colorGraph(int v, int k, int color[], int m) {
    int i, c;
    for (i = 0; i < k; i++) {
        if (color[i] == 0) {
            color[i] = 1;
            if (v == k)
                return 1;
            else
                break;
        }
    }
    for (c = 1; c <= m; c++) {
        if (isSafe(v, c, color, k)) {
            color[i] = c;
            if (colorGraph(v + 1, k, color, m))
                return 1;
            color[i] = 0;
        }
    }
    return 0;
}

int main() {
    int i, j, m, n, k, flag;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    printf("Enter the number of colors: ");
    scanf("%d", &m);
    int graph[n][n];
    printf("Enter the graph adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    int color[n];
    for (i = 0; i < n; i++)
        color[i] = 0;
    if (colorGraph(0, n, color, m)) {
        printf("\nVertex\tColor\n");
        for (i = 0; i < n; i++)
            printf("%d\t%d\n", i, color[i]);
    } else {
        printf("\nGraph coloring is not possible.\n");
    }
    return 0;
}