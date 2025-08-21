//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 10

int graph[MAX_NODES][MAX_NODES];
int n;
int m;
int colors[MAX_NODES];

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_NODES; i++) {
        for (j = 0; j < MAX_NODES; j++) {
            graph[i][j] = rand() % 2;
        }
    }
    n = rand() % MAX_NODES + 1;
    m = rand() % n * (n - 1) / 2 + 1;
    printf("n = %d, m = %d\n", n, m);
}

int dfs(int v, int c) {
    int i;
    if (colors[v] == -1) {
        colors[v] = c;
        for (i = 0; i < n; i++) {
            if (graph[v][i] == 1 && colors[i] == -1) {
                if (!dfs(i, c)) {
                    return 0;
                }
            } else if (graph[v][i] == 1 && colors[i]!= c) {
                return 0;
            }
        }
        return 1;
    } else {
        return colors[v] == c? 1 : 0;
    }
}

int main() {
    int i;
    init();
    for (i = 0; i < n; i++) {
        colors[i] = -1;
    }
    int res = 0;
    while (res == 0) {
        res = 1;
        int c = rand() % MAX_COLORS + 1;
        for (i = 0; i < n; i++) {
            if (colors[i] == -1) {
                if (!dfs(i, c)) {
                    res = 0;
                    break;
                }
            }
        }
    }
    printf("result: %d\n", res);
    return 0;
}