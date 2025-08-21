//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 10
#define MAX_COLOR 7

typedef struct {
    int vertex;
    int color;
} Vertex;

int graph[MAX_VERTICES][MAX_VERTICES];
int n, m, current_color;
Vertex vertices[MAX_VERTICES];

void initialize() {
    int i, j;
    for (i = 0; i < MAX_VERTICES; i++) {
        for (j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = 0;
        }
        vertices[i].vertex = i;
        vertices[i].color = -1;
    }
}

void print_solution() {
    int i;
    for (i = 0; i < n; i++) {
        printf("Vertex %d colored with %d\n", vertices[i].vertex, vertices[i].color);
    }
}

void backtrack(int current_vertex) {
    int i;
    if (current_vertex >= n) {
        print_solution();
        return;
    }

    for (current_color = 0; current_color < MAX_COLOR; current_color++) {
        if (isValidColor(current_vertex, current_color)) {
            vertices[current_vertex].color = current_color;
            for (i = 0; i < n; i++) {
                if (graph[current_vertex][i] && vertices[i].color == current_color) {
                    goto next_color;
                }
            }
            backtrack(current_vertex + 1);
            break;
        }
    next_color: {};
    }

    if (current_color == MAX_COLOR) {
        printf("No solution for graph %d vertices\n", n);
        return;
    }
}

int isValidColor(int vertex, int color) {
    int i;
    for (i = 0; i < n; i++) {
        if (graph[vertex][i] && vertices[i].color == color) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int i, j;

    initialize();

    n = 5;
    m = 5;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i != j) {
                graph[i][j] = 1;
            }
        }
    }

    current_color = 0;
    backtrack(0);

    return 0;
}