//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_COLORS 100
#define INF 9999

int n, m;
int graph[MAX_VERTICES][MAX_VERTICES];
int color[MAX_VERTICES];
int min_color[MAX_VERTICES];
int min_color_count[MAX_VERTICES];
int max_color_count[MAX_VERTICES];
int max_color[MAX_VERTICES];

void init() {
    for (int i = 0; i < MAX_VERTICES; i++) {
        color[i] = 0;
        min_color[i] = INF;
        min_color_count[i] = 0;
        max_color_count[i] = 0;
        max_color[i] = 0;
    }
}

void read_graph() {
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter the number of edges: ");
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        int u, v;
        printf("Enter the vertices of edge %d: ", i);
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
}

void color_graph() {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (color[i] == 0) {
            color[i] = count++;
            int k = 0;
            for (int j = 0; j < n; j++) {
                if (graph[i][j] == 1) {
                    if (min_color[j] == INF) {
                        min_color[j] = count++;
                        min_color_count[j] = 1;
                    } else if (min_color[j] == count) {
                        min_color_count[j]++;
                    }
                }
            }
            for (int j = 0; j < n; j++) {
                if (graph[i][j] == 1) {
                    if (max_color_count[j] < min_color_count[j]) {
                        max_color_count[j] = min_color_count[j];
                        max_color[j] = color[i];
                    }
                }
            }
        }
    }
}

void print_colors() {
    printf("Vertex\tColor\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
}

int main() {
    init();
    read_graph();
    color_graph();
    print_colors();

    return 0;
}