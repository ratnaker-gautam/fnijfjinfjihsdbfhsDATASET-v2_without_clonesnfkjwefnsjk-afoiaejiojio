//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#define MAX_VERTICES 100
#define MAX_COLOR 7
typedef struct {
    int vertex;
    int color;
} Vertex;
bool graph[MAX_VERTICES][MAX_VERTICES];
int n, m, best_color = MAX_COLOR;
Vertex vertices[MAX_VERTICES];
void print_graph() {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            printf("%d ", graph[i][j] ? 1 : 0);
        }
        printf("| %d |\n", vertices[i].color);
    }
}
void initialize() {
    memset(graph, 0, sizeof(graph));
    memset(vertices, -1, sizeof(vertices));
}
bool valid_color(int vertex, int color) {
    for (int i = 0; i < n; ++i) {
        if (i != vertex && graph[i][vertex] && vertices[i].color == color) {
            return false;
        }
    }
    return true;
}
void graph_coloring(int vertex, int current_color) {
    if (vertex >= n) {
        if (best_color > current_color) {
            best_color = current_color;
        }
        return;
    }
    for (int color = 1; color <= MAX_COLOR; ++color) {
        if (valid_color(vertex, color)) {
            vertices[vertex].color = color;
            for (int neighbor = 0; neighbor < n; ++neighbor) {
                if (graph[neighbor][vertex]) {
                    graph_coloring(neighbor, color);
                }
            }
        }
    }
}
int main() {
    initialize();
    srand(time(NULL));
    n = rand() % 50 + 50;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (rand() % 2 == 0) {
                graph[i][j] = true;
                graph[j][i] = true;
            }
        }
    }
    int start_vertex = rand() % n;
    printf("Graph:\n");
    print_graph();
    printf("Start vertex: %d\n", start_vertex);
    printf("Coloring result:\n");
    graph_coloring(start_vertex, 1);
    print_graph();
    printf("Best coloring result with %d colors: %d\n", best_color, best_color);
    return 0;
}