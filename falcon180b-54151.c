//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

int NUM_VERTICES = 10;
int NUM_COLORS = 3;
int **graph;
int *vertex_colors;
int *color_list;
int max_color;

void init_graph() {
    int i, j;
    srand(time(NULL));
    graph = (int **)calloc(NUM_VERTICES, sizeof(int *));
    for (i = 0; i < NUM_VERTICES; i++) {
        graph[i] = (int *)calloc(NUM_VERTICES, sizeof(int));
    }
    for (i = 0; i < NUM_VERTICES; i++) {
        for (j = 0; j < NUM_VERTICES; j++) {
            graph[i][j] = rand() % 2;
        }
    }
    vertex_colors = (int *)calloc(NUM_VERTICES, sizeof(int));
    color_list = (int *)calloc(NUM_COLORS, sizeof(int));
    max_color = -1;
}

int is_valid_color(int color) {
    int i;
    for (i = 0; i < NUM_VERTICES; i++) {
        if (graph[i][vertex_colors[i]] == color) {
            return 0;
        }
    }
    return 1;
}

void backtrack(int v) {
    int i, j;
    if (v == NUM_VERTICES - 1) {
        print_solution();
    } else {
        for (i = 0; i < NUM_COLORS; i++) {
            if (is_valid_color(i)) {
                vertex_colors[v] = i;
                for (j = 0; j < NUM_VERTICES; j++) {
                    if (graph[v][j] == 1) {
                        color_list[i] = vertex_colors[j];
                    }
                }
                backtrack(v + 1);
                break;
            }
        }
    }
}

void print_solution() {
    int i, j;
    printf("Vertex\tColor\n");
    for (i = 0; i < NUM_VERTICES; i++) {
        printf("%d\t%d\n", i, vertex_colors[i]);
    }
}

int main() {
    init_graph();
    backtrack(0);
    return 0;
}