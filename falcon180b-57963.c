//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000
#define MAX_COLOR 9
#define INF 1000000

int n, m;
int graph[MAX][MAX];
int color[MAX];
int min_color[MAX];

void init() {
    for (int i = 0; i < MAX; i++) {
        color[i] = -1;
        min_color[i] = INF;
    }
}

void read_graph() {
    freopen("graph.txt", "r", stdin);
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &graph[i][j]);
        }
    }
    fclose(stdin);
}

void print_solution(int k) {
    printf("Vertex\tColor\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
}

int count_colors(int v, int c) {
    int count = 0;
    for (int u = 0; u < n; u++) {
        if (graph[v][u] == 1) {
            if (color[u] == c) {
                count++;
            }
        }
    }
    return count;
}

void backtrack(int v, int c) {
    color[v] = c;
    for (int u = 0; u < n; u++) {
        if (graph[v][u] == 1) {
            int k = 1;
            while (k <= MAX_COLOR && (color[u] == k || count_colors(u, k) >= min_color[u])) {
                k++;
            }
            min_color[u] = k;
        }
    }
}

void color_graph() {
    srand(time(NULL));
    for (int v = 0; v < n; v++) {
        int c = rand() % MAX_COLOR + 1;
        if (color[v] == -1) {
            color[v] = c;
            backtrack(v, c);
        }
    }
}

int main() {
    init();
    read_graph();
    color_graph();
    print_solution(MAX_COLOR);
    return 0;
}