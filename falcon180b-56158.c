//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 10

int graph[MAX_VERTICES][MAX_VERTICES];
int vertex_count;
int color_count;
int colors[MAX_VERTICES];

void init_graph(int count) {
    vertex_count = count;
    for (int i = 0; i < vertex_count; i++) {
        for (int j = 0; j < vertex_count; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int v1, int v2) {
    graph[v1][v2] = 1;
    graph[v2][v1] = 1;
}

void print_graph() {
    for (int i = 0; i < vertex_count; i++) {
        for (int j = 0; j < vertex_count; j++) {
            if (graph[i][j] == 1) {
                printf("%d ", j + 1);
            }
        }
        printf("\n");
    }
}

void color_graph(int start_vertex) {
    int color = 1;
    colors[start_vertex] = color;
    color_count = 1;

    for (int i = 0; i < vertex_count; i++) {
        if (colors[i] == 0) {
            color_graph_helper(i, color);
            color++;
        }
    }
}

void color_graph_helper(int vertex, int color) {
    colors[vertex] = color;
    color_count++;

    int neighbors[MAX_VERTICES];
    int neighbor_count = 0;

    for (int i = 0; i < vertex_count; i++) {
        if (graph[vertex][i] == 1 && colors[i] == 0) {
            neighbors[neighbor_count++] = i;
        }
    }

    if (neighbor_count == 0) {
        return;
    }

    int next_color = (color % MAX_COLORS) + 1;

    while (next_color == colors[neighbors[0]] || next_color == colors[neighbors[1]]) {
        next_color = (next_color % MAX_COLORS) + 1;
    }

    colors[neighbors[0]] = next_color;
    colors[neighbors[1]] = next_color;

    for (int i = 2; i < neighbor_count; i++) {
        int k = 0;
        while (colors[neighbors[k]] == next_color) {
            k++;
        }
        colors[neighbors[i]] = next_color;
    }
}

int main() {
    srand(time(NULL));

    int count;
    printf("Enter the number of vertices: ");
    scanf("%d", &count);

    init_graph(count);

    int edges;
    printf("Enter the number of edges: ");
    scanf("%d", &edges);

    for (int i = 0; i < edges; i++) {
        int v1, v2;
        printf("Enter the endpoints of edge %d: ", i + 1);
        scanf("%d %d", &v1, &v2);
        add_edge(v1, v2);
    }

    color_graph(0);

    printf("Vertex\tColor\n");
    for (int i = 0; i < vertex_count; i++) {
        printf("%d\t%d\n", i + 1, colors[i]);
    }

    return 0;
}