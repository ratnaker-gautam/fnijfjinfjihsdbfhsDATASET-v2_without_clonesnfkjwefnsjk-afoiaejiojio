//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_V 100
#define MAX_E 1000
#define MAX_COLOR 100

int adj[MAX_V][MAX_V];
int color[MAX_V];
int n, m;

void init() {
    int i, j;
    for (i = 0; i < MAX_V; i++) {
        for (j = 0; j < MAX_V; j++) {
            adj[i][j] = 0;
        }
    }
    for (i = 0; i < MAX_V; i++) {
        color[i] = -1;
    }
}

void read_graph() {
    int u, v;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        printf("Enter the edge %d: ", i + 1);
        scanf("%d%d", &u, &v);
        adj[u][v] = 1;
        adj[v][u] = 1;
    }
}

void print_solution() {
    int i;
    printf("Vertex\tColor\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
}

int is_safe(int v, int c) {
    int i;
    for (i = 0; i < n; i++) {
        if (adj[v][i] == 1 && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

void color_graph() {
    int v, c;
    srand(time(0));
    for (v = 0; v < n; v++) {
        color[v] = rand() % MAX_COLOR;
    }
    int k = 0;
    while (k < n) {
        int u = rand() % n;
        while (color[u] == -1) {
            u = rand() % n;
        }
        int c = color[u];
        if (is_safe(u, c)) {
            color[u] = -1;
            k++;
        }
    }
}

int main() {
    init();
    read_graph();
    color_graph();
    print_solution();
    return 0;
}