//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 6
#define INF 999999

int n, m;
int graph[MAX_VERTICES][MAX_VERTICES];
int color[MAX_VERTICES];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = rand() % 2;
        }
    }
    n = 10;
    m = 20;
}

void print_solution(int solution[MAX_VERTICES]) {
    printf("Solution:\n");
    for (int i = 0; i < n; i++) {
        printf("%d: %d\n", i, solution[i]);
    }
}

int is_valid(int solution[MAX_VERTICES], int v, int c) {
    for (int u = 0; u < n; u++) {
        if (graph[v][u] && solution[u] == c) {
            return 0;
        }
    }
    return 1;
}

int dfs(int v, int c, int solution[MAX_VERTICES]) {
    if (v == n) {
        return 1;
    }
    color[v] = c;
    for (int i = 0; i < MAX_COLORS; i++) {
        if (is_valid(solution, v, i)) {
            solution[v] = i;
            if (dfs(v + 1, i, solution)) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    init();
    int solution[MAX_VERTICES];
    int max_colors = 0;
    for (int i = 0; i < 100; i++) {
        memset(solution, -1, sizeof(solution));
        int colors_used = dfs(0, 0, solution);
        if (colors_used > max_colors) {
            max_colors = colors_used;
            printf("New maximum colors used: %d\n", max_colors);
        }
    }
    print_solution(solution);
    return 0;
}