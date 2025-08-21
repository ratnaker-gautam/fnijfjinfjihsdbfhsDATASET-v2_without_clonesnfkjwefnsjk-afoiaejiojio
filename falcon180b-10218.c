//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define V 9
#define INF INT_MAX

int graph[V][V];
int min_color[V];
int color[V];
int parent[V];

void init_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = rand() % 3;
        }
    }
}

void init_color() {
    int i;
    for (i = 0; i < V; i++) {
        min_color[i] = INF;
        color[i] = -1;
        parent[i] = -1;
    }
}

void find_min_color(int v) {
    int i;
    int min = INF;
    int u = -1;
    for (i = 0; i < V; i++) {
        if (color[i] == -1 && graph[v][i]!= 0) {
            if (min_color[i] < min) {
                min = min_color[i];
                u = i;
            }
        }
    }
    if (u!= -1) {
        color[v] = (color[u] + 1) % 3;
        min_color[u] = min_color[v];
        parent[v] = u;
    }
}

void color_graph() {
    int i;
    for (i = 0; i < V; i++) {
        if (color[i] == -1) {
            color[i] = 0;
            find_min_color(i);
        }
    }
}

void print_color() {
    int i;
    printf("Color of each vertex:\n");
    for (i = 0; i < V; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_graph();
    init_color();
    color_graph();
    print_color();
    return 0;
}