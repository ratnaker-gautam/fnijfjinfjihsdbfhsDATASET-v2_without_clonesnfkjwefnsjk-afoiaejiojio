//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 7

int adj_matrix[MAX_VERTICES][MAX_VERTICES] = { 0 };
int colors[MAX_VERTICES] = { 0 };

void init_graph(int vertices) {
    for(int i = 0; i < vertices; i++) {
        for(int j = 0; j < vertices; j++) {
            adj_matrix[i][j] = 0;
        }
    }
}

void add_edge(int v1, int v2) {
    adj_matrix[v1][v2] = 1;
    adj_matrix[v2][v1] = 1;
}

int is_safe(int v, int c, int colors[], int i) {
    for(int j = 0; j < i; j++) {
        if(colors[j] == c) {
            if(adj_matrix[j][v] == 1) {
                return 0;
            }
        }
    }
    return 1;
}

void color_graph(int vertices, int colors[], int i) {
    int v = 0;
    while(v < vertices) {
        int c = i % MAX_COLORS;
        if(is_safe(v, c, colors, i)) {
            colors[v] = c;
            v++;
        } else {
            i--;
        }
    }
}

void print_graph(int vertices, int colors[]) {
    for(int i = 0; i < vertices; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int main() {
    int vertices, edges;
    printf("Enter number of vertices: ");
    scanf("%d", &vertices);
    printf("Enter number of edges: ");
    scanf("%d", &edges);

    init_graph(vertices);

    printf("Enter edges (u v):\n");
    for(int i = 0; i < edges; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
    }

    srand(time(NULL));
    int colors[MAX_VERTICES] = { 0 };

    for(int i = 0; i < vertices; i++) {
        colors[i] = rand() % MAX_COLORS;
    }

    color_graph(vertices, colors, vertices);

    printf("Colored graph:\n");
    print_graph(vertices, colors);

    return 0;
}