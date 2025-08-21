//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define C 4
#define N (V * V)

int graph[V][V];
int color[V];

void init() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void print_solution(int n, int color[]) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d ", color[i]);
    }
    printf("\n");
}

int is_safe(int v, int c, int color[], int k) {
    if (color[v] == c)
        return 1;
    if (color[v] == -c)
        return 0;
    if (color[v] == 0) {
        color[v] = c;
        for (int i = 0; i < V; i++) {
            if (graph[v][i] == 1 &&!is_safe(i, -c, color, k)) {
                color[v] = 0;
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

void backtrack(int k) {
    if (k == V) {
        print_solution(V, color);
        exit(0);
    }
    int i;
    for (i = 1; i <= C; i++) {
        if (is_safe(k, i, color, V)) {
            color[k] = i;
            backtrack(k + 1);
        }
    }
}

int main() {
    int i, j;
    init();
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 2);
    add_edge(2, 0);
    add_edge(2, 3);
    add_edge(3, 4);
    add_edge(4, 5);
    add_edge(5, 6);
    add_edge(6, 7);
    add_edge(7, 8);
    add_edge(8, 5);
    srand(time(NULL));
    int start = rand() % V;
    backtrack(start);
    return 0;
}