//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define N 5
#define C 4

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
    graph[u][v] = graph[v][u] = 1;
}

void print_matrix(int mat[V][V]) {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void print_solution(int sol[V]) {
    int i;
    for (i = 0; i < V; i++) {
        printf("%d ", sol[i]);
    }
    printf("\n");
}

int is_safe(int node, int color, int sol[], int c, int k) {
    int i;
    for (i = 0; i < k; i++) {
        if (sol[i] == color || (graph[sol[i]][node] == 1 && color == c + 1)) {
            return 0;
        }
    }
    return 1;
}

void backtrack(int node, int n, int sol[], int c, int k) {
    if (k == n) {
        print_solution(sol);
        return;
    }
    int i;
    for (i = 1; i <= C; i++) {
        if (is_safe(node, i, sol, c, k)) {
            color[node] = i;
            sol[k] = node;
            backtrack(node + 1, n, sol, i, k + 1);
        }
    }
}

int main() {
    int i, j, k;
    srand(time(NULL));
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
    add_edge(8, 7);
    int sol[V];
    int color[V];
    backtrack(0, V, sol, 1, 0);
    return 0;
}