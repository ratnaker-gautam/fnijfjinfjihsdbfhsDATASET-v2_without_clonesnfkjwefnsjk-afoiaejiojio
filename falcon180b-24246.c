//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXN 1000

int graph[MAXN][MAXN];
int n, m;
int color[MAXN];
int result[MAXN];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAXN; i++) {
        color[i] = -1;
    }
}

void read_graph() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = graph[v][u] = 1;
    }
}

void print_result() {
    for (int i = 0; i < n; i++) {
        printf("%d ", result[i] + 1);
    }
    printf("\n");
}

void backtrack(int k) {
    if (k == n) {
        for (int i = 0; i < n; i++) {
            printf("%d ", result[i] + 1);
        }
        printf("\n");
        return;
    }

    int c = 1;
    while (color[k] == -1 || graph[k][color[k]] == 0) {
        color[k] = (rand() % 6) + 1;
    }

    for (int i = 0; i < n; i++) {
        if (graph[k][i] == 1 && color[i] == -1) {
            color[i] = (color[k] + 1) % 6;
        }
    }

    backtrack(k + 1);
}

int main() {
    init();
    read_graph();
    backtrack(0);
    return 0;
}