//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000
#define WHITE 0
#define GRAY 1
#define BLACK 2

int graph[MAX][MAX], n, m;
int visited[MAX];
int parent[MAX];
int color[MAX];

void init(void) {
    memset(graph, 0, sizeof(graph));
    memset(visited, 0, sizeof(visited));
    memset(color, 0, sizeof(color));
    memset(parent, -1, sizeof(parent));
}

void dfs(int u, int c) {
    visited[u] = 1;
    color[u] = c;
    for (int v = 0; v < n; v++) {
        if (graph[u][v] &&!visited[v]) {
            parent[v] = u;
            dfs(v, c);
        }
    }
}

int main() {
    int i, j;
    char ch;
    scanf("%d %d", &n, &m);
    init();
    for (i = 0; i < m; i++) {
        scanf("%c", &ch);
        for (j = 0; j < n; j++) {
            if (ch == 'Y' || ch == 'y') {
                graph[i][j] = 1;
            }
        }
    }
    int k = 0;
    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, k++);
        }
    }
    printf("Vertex\tColor\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
    return 0;
}