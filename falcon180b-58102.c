//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_V 1000
#define MAX_E 1000000
#define MAX_C 1000000

int V, E, C;
int graph[MAX_V][MAX_V];
int color[MAX_V];

void init() {
    for (int i = 0; i < MAX_V; i++) {
        for (int j = 0; j < MAX_V; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

int dfs(int u, int c) {
    color[u] = c;
    for (int v = 0; v < V; v++) {
        if (graph[u][v] && color[v] == -1) {
            int new_c = dfs(v, c);
            if (new_c == -1) {
                return -1;
            }
        } else if (graph[u][v] && color[v]!= c && color[v]!= -1) {
            return -1;
        }
    }
    return c;
}

int color_graph() {
    int start_time = clock();
    int max_c = 0;
    for (int c = 0; c < MAX_C; c++) {
        int success = 0;
        for (int i = 0; i < V; i++) {
            if (color[i] == -1) {
                color[i] = c;
                success = dfs(i, c);
                if (success == -1) {
                    break;
                }
            }
        }
        if (success == -1) {
            break;
        }
        if (c > max_c) {
            max_c = c;
        }
    }
    int end_time = clock();
    printf("Coloring completed in %dms\n", end_time - start_time);
    return max_c;
}

int main() {
    init();
    int u, v;
    printf("Enter the number of vertices: ");
    scanf("%d", &V);
    printf("Enter the number of edges: ");
    scanf("%d", &E);
    printf("Enter the edges (u v): ");
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        add_edge(u, v);
    }
    int max_c = color_graph();
    printf("Maximum number of colors used: %d\n", max_c);
    return 0;
}