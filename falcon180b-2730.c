//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 10

int graph[MAX_VERTICES][MAX_VERTICES] = {0};
int num_vertices = 0;
int num_edges = 0;
int num_colors = 0;
int *color_map = NULL;

void add_vertex() {
    num_vertices++;
    int i, j;
    for (i = 0; i < num_vertices; i++) {
        for (j = 0; j < num_vertices; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int v1, int v2) {
    graph[v1][v2] = 1;
    graph[v2][v1] = 1;
    num_edges++;
}

void create_graph(int num_vertices, int num_edges) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < num_edges; i++) {
        int v1 = rand() % num_vertices;
        int v2 = rand() % num_vertices;
        while (graph[v1][v2] == 1) {
            v2 = rand() % num_vertices;
        }
        add_edge(v1, v2);
    }
}

int is_valid_color(int v, int color) {
    int i;
    for (i = 0; i < num_colors; i++) {
        if (color_map[i] == v) {
            return 0;
        }
    }
    return 1;
}

int color_graph() {
    int i, j;
    int colors[MAX_VERTICES] = {0};
    int num_colors_used = 0;
    color_map = (int *)malloc(num_vertices * sizeof(int));
    for (i = 0; i < num_vertices; i++) {
        color_map[i] = -1;
    }
    for (i = 0; i < num_vertices; i++) {
        int color = rand() % MAX_COLORS;
        while (!is_valid_color(i, color)) {
            color = rand() % MAX_COLORS;
        }
        color_map[i] = color;
        colors[color] = 1;
        num_colors_used++;
    }
    return num_colors_used;
}

void print_graph() {
    int i, j;
    for (i = 0; i < num_vertices; i++) {
        for (j = 0; j < num_vertices; j++) {
            if (graph[i][j] == 1) {
                printf("%d - %d (color %d)\n", i, j, color_map[i]);
            }
        }
    }
}

int main() {
    int num_vertices, num_edges;
    printf("Enter the number of vertices: ");
    scanf("%d", &num_vertices);
    printf("Enter the number of edges: ");
    scanf("%d", &num_edges);
    create_graph(num_vertices, num_edges);
    printf("Graph:\n");
    print_graph();
    int num_colors_used = color_graph();
    printf("\nNumber of colors used: %d\n", num_colors_used);
    return 0;
}