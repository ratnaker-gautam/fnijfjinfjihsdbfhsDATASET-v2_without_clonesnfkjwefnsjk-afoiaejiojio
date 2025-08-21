//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 7

int graph[MAX_VERTICES][MAX_VERTICES] = {0};
int color[MAX_VERTICES] = {0};

int n, m;
int min_colors = 0;
int max_colors = 0;

void create_graph() {
    int i, j;

    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter the number of edges: ");
    scanf("%d", &m);

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }

    printf("Enter the edges (u v): ");
    for (i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = graph[v][u] = 1;
    }
}

void dfs(int v, int c) {
    color[v] = c;
    for (int u = 0; u < n; u++) {
        if (graph[v][u] &&!color[u]) {
            if (min_colors == 0 || min_colors == c) {
                min_colors = c;
            }
            if (max_colors == 0 || max_colors == c) {
                max_colors = c;
            }
            dfs(u, (c + 1) % MAX_COLORS);
        }
    }
}

int main() {
    srand(time(0));

    int i, j, k;

    printf("Enter the number of vertices (up to %d): ", MAX_VERTICES);
    scanf("%d", &n);

    printf("Enter the number of edges (up to %d): ", n * (n - 1) / 2);
    scanf("%d", &m);

    create_graph();

    int start_vertex = rand() % n;
    dfs(start_vertex, rand() % MAX_COLORS);

    printf("Minimum number of colors: %d\n", min_colors);
    printf("Maximum number of colors: %d\n", max_colors);

    return 0;
}