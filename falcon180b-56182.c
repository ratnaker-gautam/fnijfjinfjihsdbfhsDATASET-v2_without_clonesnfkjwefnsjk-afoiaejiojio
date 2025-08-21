//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];
int n, m, k;

void init_graph(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                graph[i][j] = 0;
            } else {
                graph[i][j] = rand() % 2;
            }
        }
    }
}

int is_valid(int node, int color) {
    for (int i = 0; i < n; i++) {
        if (graph[node][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

int color_graph(int node, int color) {
    if (node == n) {
        return 1;
    }
    int i;
    for (i = 0; i < k; i++) {
        if (is_valid(node, i)) {
            colors[node] = i;
            if (color_graph(node + 1, i)) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    n = rand() % MAX_NODES + 1;
    m = rand() % n;
    k = rand() % MAX_COLORS + 1;
    init_graph(n);
    int i, j;
    for (i = 0; i < n; i++) {
        if (graph[i][i] == 0) {
            continue;
        }
        for (j = i + 1; j < n; j++) {
            if (graph[i][j] == 0) {
                graph[i][j] = 1;
                graph[j][i] = 1;
            }
        }
    }
    int res = color_graph(0, 0);
    if (res) {
        printf("Coloring:");
        for (i = 0; i < n; i++) {
            printf(" %d", colors[i]);
        }
        printf("\n");
    } else {
        printf("No coloring found\n");
    }
    return 0;
}