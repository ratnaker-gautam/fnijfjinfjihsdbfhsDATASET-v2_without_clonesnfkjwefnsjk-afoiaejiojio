//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_V 100
#define MAX_E 1000
#define INF 999

int n, m;
int graph[MAX_V][MAX_V];
int color[MAX_V];

void init() {
    for (int i = 0; i < MAX_V; i++) {
        for (int j = 0; j < MAX_V; j++) {
            graph[i][j] = 0;
        }
    }
}

void read_graph() {
    printf("Enter the number of vertices and edges: ");
    scanf("%d%d", &n, &m);

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
}

int dfs(int u, int c) {
    color[u] = c;
    for (int v = 0; v < n; v++) {
        if (graph[u][v] == 1 && color[v] == 0) {
            int k = 1;
            while (color[k]!= 0) {
                k++;
            }
            if (dfs(v, k) == 0) {
                return 0;
            }
        } else if (graph[u][v] == 1 && color[v]!= 0 && color[v]!= c + 1) {
            return 0;
        }
    }
    return 1;
}

int main() {
    init();
    read_graph();

    int max_color = 0;
    for (int i = 0; i < n; i++) {
        if (color[i] == 0) {
            if (dfs(i, 1) == 0) {
                printf("Graph cannot be colored with %d colors.\n", max_color + 1);
                exit(0);
            }
            max_color = INF;
        }
    }

    printf("Graph can be colored with %d colors.\n", max_color);

    return 0;
}