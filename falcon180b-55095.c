//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define C 3

int graph[V][V];

int color[V];

void init_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
}

void init_color() {
    int i;
    for (i = 0; i < V; i++) {
        color[i] = -1;
    }
}

int is_safe(int v, int c, int j) {
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return 0;
        }
        if (graph[i][j] == 1 && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

void color_graph(int v, int c) {
    int i, j;
    color[v] = c;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1) {
            if (is_safe(i, c, v)) {
                color_graph(i, c);
            } else {
                c++;
                color_graph(i, c);
            }
        }
    }
}

int main() {
    int i, j;
    init_graph();
    init_color();
    srand(time(NULL));
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (rand() % 2 == 0) {
                graph[i][j] = 1;
            }
        }
    }
    for (i = 0; i < V; i++) {
        color_graph(i, 0);
        printf("%d ", color[i]);
    }
    printf("\n");
    return 0;
}