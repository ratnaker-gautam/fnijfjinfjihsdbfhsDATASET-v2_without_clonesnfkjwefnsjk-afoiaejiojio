//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define TRUE 1
#define FALSE 0

int n, m, i, j, k, l, u, v, w, c, s, t, count;
int graph[MAX][MAX];
int color[MAX];
int parent[MAX];

void init() {
    for (i = 0; i < MAX; i++) {
        color[i] = -1;
        parent[i] = -1;
    }
}

void create_graph() {
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter the number of edges: ");
    scanf("%d", &m);

    printf("Enter the edges with their weights: \n");

    for (i = 0; i < m; i++) {
        scanf("%d %d %d", &u, &v, &w);
        graph[u][v] = w;
        graph[v][u] = w;
    }
}

void dfs(int v) {
    color[v] = 1;
    for (j = 0; j < n; j++) {
        if (graph[v][j]!= 0 && color[j] == 0) {
            parent[j] = v;
            dfs(j);
        }
    }
}

int main() {
    init();
    create_graph();

    for (i = 0; i < n; i++) {
        if (color[i] == 0) {
            dfs(i);
            s++;
        }
    }

    printf("The minimum number of colors required is %d\n", s);

    return 0;
}