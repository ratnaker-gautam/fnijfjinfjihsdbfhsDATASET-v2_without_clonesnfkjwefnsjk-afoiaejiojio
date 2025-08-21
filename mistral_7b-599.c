//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_EDGES 500
#define MAX_COLOR INT_MAX

typedef struct {
    int start, end;
} Edge;

typedef struct {
    int vertex, color;
} Node;

bool is_valid_color(int graph[MAX_VERTICES][MAX_VERTICES], int vertex, int color) {
    for (int i = 0; i < vertex; i++) {
        if (graph[i][vertex] != -1 && graph[i][vertex] == color)
            return false;
        if (graph[vertex][i] != -1 && graph[vertex][i] == color)
            return false;
    }

    return true;
}

bool graph_coloring(int graph[MAX_VERTICES][MAX_VERTICES], int vertex) {
    if (vertex >= MAX_VERTICES)
        return true;

    for (int color = 0; color < MAX_COLOR; color++) {
        if (is_valid_color(graph, vertex, color)) {
            graph[vertex][vertex] = color;
            for (int i = 0; i < vertex; i++) {
                if (graph_coloring(graph, i + 1))
                    break;
                else {
                    graph[vertex][vertex] = -1;
                    break;
                }
            }
            if (vertex == MAX_VERTICES - 1)
                return true;
        }
    }

    return false;
}

void print_graph(int graph[MAX_VERTICES][MAX_VERTICES], int vertex) {
    printf("Adjacency matrix representation of the graph:\n");

    for (int i = 0; i < vertex; i++) {
        printf("[");
        for (int j = 0; j < vertex; j++) {
            if (i == j)
                printf("%d, ", graph[i][j]);
            else
                printf("%d%s", graph[i][j], j == vertex - 1 ? "" : ", ");
        }
        printf("]\n");
    }
}

int main() {
    int graph[MAX_VERTICES][MAX_VERTICES] = {{-1}, {0, 1, 1, 0, 0}, {1, 0, 1, 1, 1}, {1, 1, 1, 0, 1}, {0, 0, 1, 1, 0}};
    int vertex = sizeof(graph[0]) / sizeof(int);

    if (!graph_coloring(graph, 0)) {
        printf("Graph cannot be colored.\n");
        print_graph(graph, vertex);
        return 1;
    }

    printf("Colors assigned to vertices:\n");
    for (int i = 0; i < vertex; i++) {
        printf("Vertex %d: Color %d\n", i, graph[i][i]);
    }

    return 0;
}