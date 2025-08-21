//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_COLORS 10

typedef struct {
    int node;
    int color;
} Edge;

int graph[MAX_NODES][MAX_NODES];
int n, m;
int colors[MAX_COLORS];
int color_count = 0;

void init_graph() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = 0; j < MAX_NODES; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void print_solution() {
    for (int i = 0; i < n; i++) {
        printf("Node %d: ", i);
        for (int j = 0; j < m; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void color_graph() {
    int *visited = calloc(n, sizeof(int));
    int color = 0;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            color_count = 0;
            dfs(i, visited, color, &color_count);
            colors[color_count] = color;
            color++;
        }
    }
}

void dfs(int node, int *visited, int color, int *color_count) {
    visited[node] = 1;
    for (int i = 0; i < m; i++) {
        if (graph[node][i] &&!visited[i]) {
            dfs(i, visited, color, color_count);
        }
    }
}

int main() {
    printf("Enter the number of nodes: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);

    init_graph();

    printf("Adjacency matrix:\n");
    print_solution();

    color_graph();

    printf("Colors used:\n");
    for (int i = 0; i < color_count; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");

    return 0;
}