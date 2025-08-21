//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 7
#define MAX_ITERATIONS 1000

int num_vertices;
int graph[MAX_VERTICES][MAX_VERTICES];
int colors[MAX_VERTICES];
int num_colors;

void initialize_graph() {
    int i, j;
    for (i = 0; i < num_vertices; i++) {
        for (j = 0; j < num_vertices; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void initialize_colors() {
    int i;
    for (i = 0; i < num_vertices; i++) {
        colors[i] = rand() % MAX_COLORS;
    }
    num_colors = MAX_COLORS;
}

void print_graph() {
    int i, j;
    for (i = 0; i < num_vertices; i++) {
        for (j = 0; j < num_vertices; j++) {
            if (graph[i][j] == 1) {
                printf("%d ", colors[i]);
            } else {
                printf("-1 ");
            }
        }
        printf("\n");
    }
}

int is_valid_coloring(int vertex, int color) {
    int i;
    for (i = 0; i < num_vertices; i++) {
        if (graph[vertex][i] == 1 && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

void find_colors(int vertex, int color) {
    int i;
    if (color == num_colors) {
        num_colors++;
    }
    colors[vertex] = color;
    for (i = 0; i < num_vertices; i++) {
        if (graph[vertex][i] == 1) {
            if (is_valid_coloring(i, color)) {
                colors[i] = color;
            } else {
                find_colors(i, color);
            }
        }
    }
}

int main() {
    srand(time(0));
    num_vertices = rand() % MAX_VERTICES;
    initialize_graph();
    initialize_colors();
    find_colors(0, 0);
    print_graph();
    return 0;
}