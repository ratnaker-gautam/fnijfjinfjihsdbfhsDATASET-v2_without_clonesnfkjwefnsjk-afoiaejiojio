//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 10

int graph[MAX_VERTICES][MAX_VERTICES] = {0};
int colors[MAX_VERTICES] = {0};
int n, m;

void init_graph() {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }
}

void init_colors() {
    int i;
    for (i = 0; i < n; i++) {
        colors[i] = 0;
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (graph[i][j] == 1) {
                printf("%d ", colors[i]);
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

void color_graph(int v) {
    int i, j;
    for (i = 0; i < n; i++) {
        if (graph[v][i] == 1) {
            for (j = 0; j < MAX_COLORS; j++) {
                if (colors[i] == j) {
                    colors[v] = j;
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);
    init_graph();
    init_colors();
    printf("Graph:\n");
    print_graph();
    for (i = 0; i < m; i++) {
        int u, v;
        printf("Enter the vertices for edge %d: ", i);
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
        color_graph(u);
        color_graph(v);
        printf("Graph after adding edge %d:\n", i);
        print_graph();
    }
    return 0;
}