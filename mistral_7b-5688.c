//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 15
#define COLOR_COUNT 6

typedef struct {
    int vertex;
    bool visited;
    int color;
} Vertex;

void initialize_graph(int graph[][MAX_VERTICES], int vertices_count) {
    int i, j;

    for (i = 0; i < vertices_count; ++i) {
        for (j = 0; j < vertices_count; ++j) {
            graph[i][j] = -1;
        }
    }
}

void add_edge(int graph[][MAX_VERTICES], int vertex1, int vertex2) {
    graph[vertex1][vertex2] = 0;
    graph[vertex2][vertex1] = 0;
}

void dfs(int graph[][MAX_VERTICES], int current_vertex, int colors[][MAX_VERTICES], int color) {
    colors[current_vertex][current_vertex] = color;
    bool visited[MAX_VERTICES] = {false};

    visited[current_vertex] = true;

    for (int neighbor = 0; neighbor < MAX_VERTICES; ++neighbor) {
        if (graph[current_vertex][neighbor] != -1 && !visited[neighbor]) {
            int new_color = (color % COLOR_COUNT + 1) % COLOR_COUNT;
            dfs(graph, neighbor, colors, new_color);
        }
    }
}

void graph_coloring(int graph[][MAX_VERTICES], int vertices_count) {
    int colors[MAX_VERTICES][MAX_VERTICES];

    srand(time(NULL));

    for (int vertex = 0; vertex < vertices_count; ++vertex) {
        int initial_color = rand() % COLOR_COUNT;
        dfs(graph, vertex, colors, initial_color);
    }

    printf("\nVertex\tColor\n");

    for (int vertex = 0; vertex < vertices_count; ++vertex) {
        printf("%d\t%d\n", vertex, colors[vertex][vertex]);
    }
}

int main() {
    int vertices_count = 5;

    int graph[MAX_VERTICES][MAX_VERTICES];
    initialize_graph(graph, vertices_count);

    add_edge(graph, 0, 1);
    add_edge(graph, 0, 3);
    add_edge(graph, 1, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 3);
    add_edge(graph, 3, 4);

    graph_coloring(graph, vertices_count);

    return 0;
}