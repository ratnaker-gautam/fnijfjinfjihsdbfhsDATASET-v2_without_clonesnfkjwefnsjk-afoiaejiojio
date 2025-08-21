//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_V 100
#define MAX_E 1000
#define MAX_C 6
#define WHITE 0
#define GRAY 1
#define BLACK 2

typedef struct {
    int v;
    int w;
} edge;

typedef struct {
    int v;
    int c;
} vertex;

int V, E;
int color[MAX_V];
int parent[MAX_V];
int graph[MAX_V][MAX_V];

void init() {
    memset(color, WHITE, sizeof(color));
    memset(parent, -1, sizeof(parent));
    memset(graph, 0, sizeof(graph));
}

int find_parent(int v) {
    if (parent[v] == -1)
        return v;
    else
        return find_parent(parent[v]);
}

void merge(int v, int u) {
    int pv = find_parent(v);
    int pu = find_parent(u);
    if (pv!= pu) {
        parent[pv] = pu;
    }
}

int is_safe(int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c)
            return 0;
    }
    return 1;
}

void color_graph(int v, int c) {
    color[v] = c;
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == WHITE) {
            parent[i] = v;
            color_graph(i, c + 1);
        }
    }
}

int main() {
    int i, j;
    int m;
    int u, v;
    int c;

    scanf("%d %d", &V, &E);

    init();

    for (i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    for (c = 1; c <= V; c++) {
        for (i = 0; i < V; i++) {
            if (color[i] == WHITE && is_safe(i, c)) {
                color_graph(i, c);
            }
        }
    }

    printf("Vertex\tColor\n");
    for (i = 0; i < V; i++) {
        printf("%d\t%d\n", i, color[i]);
    }

    return 0;
}