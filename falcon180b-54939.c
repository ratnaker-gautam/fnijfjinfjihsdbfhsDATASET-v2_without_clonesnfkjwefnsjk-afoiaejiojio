//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define V 9
#define E 16
#define INF INT_MAX
#define DEBUG 1

int adj[V][V];
int color[V];
int n, m;
int min_color = 1;

void init() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            adj[i][j] = 0;
        }
        color[i] = 0;
    }
}

void read_graph() {
    int i, u, v;
    FILE *fp;
    fp = fopen("graph.txt", "r");
    fscanf(fp, "%d %d", &n, &m);
    for (i = 0; i < m; i++) {
        fscanf(fp, "%d %d", &u, &v);
        adj[u][v] = adj[v][u] = 1;
    }
    fclose(fp);
}

int dfs(int v, int c) {
    int i;
    color[v] = c;
    for (i = 0; i < V; i++) {
        if (adj[v][i] &&!color[i]) {
            int res = dfs(i, c + 1);
            if (res == 0) {
                return 0;
            }
        } else if (i!= v && adj[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

int graph_coloring() {
    int i, j, k;
    srand(time(NULL));
    for (k = 0; k < 100; k++) {
        for (i = 0; i < V; i++) {
            color[i] = rand() % min_color;
        }
        if (dfs(0, 1)) {
            min_color = color[0];
            break;
        }
    }
    return min_color;
}

int main() {
    init();
    read_graph();
    int res = graph_coloring();
    printf("Minimum number of colors: %d\n", res);
    return 0;
}