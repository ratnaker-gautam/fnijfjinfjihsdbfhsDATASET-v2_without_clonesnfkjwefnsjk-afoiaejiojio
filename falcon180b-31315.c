//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 100

int graph[MAX_VERTICES][MAX_VERTICES];
int n, m;
int colors[MAX_VERTICES];
int num_colors;

void init() {
    n = 0;
    m = 0;
    num_colors = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = 0;
        }
    }
}

void read_graph() {
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter number of edges: ");
    scanf("%d", &m);

    printf("Enter %d edges:\n", m);
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
}

void color_graph(int v, int color) {
    colors[v] = color;
    for (int u = 0; u < n; u++) {
        if (graph[u][v] == 1) {
            int new_color = -1;
            for (int i = 0; i < MAX_COLORS; i++) {
                if (i!= color && i!= colors[u]) {
                    new_color = i;
                    break;
                }
            }
            if (new_color == -1) {
                num_colors++;
                new_color = num_colors - 1;
            }
            colors[u] = new_color;
            color_graph(u, new_color);
        }
    }
}

void print_colors() {
    printf("Colors:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int main() {
    init();
    read_graph();
    color_graph(0, 0);
    print_colors();

    return 0;
}