//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define NUM_COLORS 3
#define NUM_VERTICES 5

int graph[NUM_VERTICES][NUM_VERTICES];
int colors[NUM_VERTICES];

int is_safe(int vertex, int color) {
    for (int i = 0; i < NUM_VERTICES; i++) {
        if (graph[vertex][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

int graph_color(int vertex) {
    if (vertex == NUM_VERTICES) {
        return 1;
    }

    for (int color = 0; color < NUM_COLORS; color++) {
        if (is_safe(vertex, color)) {
            colors[vertex] = color;

            if (graph_color(vertex + 1)) {
                return 1;
            }

            colors[vertex] = -1;
        }
    }

    return 0;
}

int main() {
    // Initialize the graph as per a given problem.
    for (int i = 0; i < NUM_VERTICES; i++) {
        for (int j = 0; j < NUM_VERTICES; j++) {
            graph[i][j] = 0;
        }
    }

    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[1][2] = 1;
    graph[1][3] = 1;
    graph[2][3] = 1;
    graph[3][4] = 1;

    for (int i = 0; i < NUM_VERTICES; i++) {
        colors[i] = -1;
    }

    if (graph_color(0)) {
        printf("Graph can be colored.");
        for (int i = 0; i < NUM_VERTICES; i++) {
            printf("Vertex %d: Color %d\n", i, colors[i]);
        }
    } else {
        printf("Graph cannot be colored.");
    }

    return 0;
}