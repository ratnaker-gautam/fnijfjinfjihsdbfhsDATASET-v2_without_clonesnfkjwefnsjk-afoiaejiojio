//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define V 9
#define C 4

int graph[V][V];
int n, m;
int color[V];
int min_color[C];
int count[C];
int visited[V];

void init() {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
    for (int i = 0; i < C; i++) {
        min_color[i] = INT_MAX;
    }
    for (int i = 0; i < C; i++) {
        count[i] = 0;
    }
}

void read_graph() {
    printf("Enter the number of vertices and edges:\n");
    scanf("%d %d", &n, &m);
    printf("Enter the edges:\n");
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
}

void color_graph(int v) {
    visited[v] = 1;
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && visited[i] == 0) {
            color[i] = color[v] + 1;
            if (color[i] < min_color[color[i]]) {
                min_color[color[i]] = color[i];
            }
            count[color[i]]++;
            color_graph(i);
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    read_graph();
    for (int i = 0; i < V; i++) {
        if (visited[i] == 0) {
            color[i] = rand() % C;
            min_color[color[i]] = color[i];
            count[color[i]] = 1;
            color_graph(i);
        }
    }
    printf("Vertex\tColor\n");
    for (int i = 0; i < V; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
    printf("\nMinimum colors used: %d\n", min_color[C - 1]);
    return 0;
}