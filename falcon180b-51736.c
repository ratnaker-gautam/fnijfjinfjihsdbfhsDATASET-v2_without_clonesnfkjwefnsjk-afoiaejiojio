//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_V 100

int graph[MAX_V][MAX_V] = {0};

int color[MAX_V] = {0};

int chromatic_number(int v) {
    int i, j, k;
    int count = 0;
    for (i = 0; i < v; i++) {
        count += color[i];
    }
    return count;
}

void color_graph(int v) {
    int i, j, k;
    for (i = 0; i < v; i++) {
        for (j = 0; j < v; j++) {
            graph[i][j] = 0;
        }
    }
    int count = 1;
    for (i = 0; i < v; i++) {
        for (j = 0; j < v; j++) {
            if (graph[i][j] == 0) {
                graph[i][j] = count;
                color[i] += count;
                count++;
            }
        }
    }
}

void print_graph(int v) {
    int i, j;
    for (i = 0; i < v; i++) {
        for (j = 0; j < v; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int v, e;
    printf("Enter the number of vertices: ");
    scanf("%d", &v);
    printf("Enter the number of edges: ");
    scanf("%d", &e);
    int u, w;
    printf("Enter the edges:\n");
    for (int i = 0; i < e; i++) {
        scanf("%d %d", &u, &w);
        graph[u][w] = 1;
        graph[w][u] = 1;
    }
    color_graph(v);
    printf("The graph has been colored with %d colors.\n", chromatic_number(v));
    printf("The colored graph:\n");
    print_graph(v);
    return 0;
}