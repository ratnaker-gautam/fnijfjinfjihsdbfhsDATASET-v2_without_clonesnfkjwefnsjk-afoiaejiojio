//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define VERTEX_COUNT 20
#define EDGE_COUNT 30

int graph[VERTEX_COUNT][VERTEX_COUNT];
int colors[VERTEX_COUNT];

void initialize_graph() {
    int i, j;
    for (i = 0; i < VERTEX_COUNT; i++) {
        for (j = 0; j < VERTEX_COUNT; j++) {
            graph[i][j] = 0;
        }
    }
}

void generate_edges() {
    int i, j;
    for (i = 0; i < VERTEX_COUNT; i++) {
        for (j = i + 1; j < VERTEX_COUNT; j++) {
            graph[i][j] = 1;
            graph[j][i] = 1;
        }
    }
}

int is_valid_color(int vertex, int color) {
    int i;
    for (i = 0; i < VERTEX_COUNT; i++) {
        if (graph[vertex][i] == 1 && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

void backtrack(int vertex, int color) {
    int i;
    for (i = 0; i < VERTEX_COUNT; i++) {
        if (graph[vertex][i] == 1 && colors[i] == -1) {
            colors[i] = color;
            if (!is_valid_color(i, color)) {
                colors[i] = -1;
                backtrack(i, color);
            }
        }
    }
}

void color_graph() {
    int i;
    for (i = 0; i < VERTEX_COUNT; i++) {
        colors[i] = -1;
    }
    int color = 0;
    while (color < VERTEX_COUNT) {
        int vertex = rand() % VERTEX_COUNT;
        if (colors[vertex] == -1) {
            colors[vertex] = color;
            backtrack(vertex, color);
            color++;
        }
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < VERTEX_COUNT; i++) {
        for (j = 0; j < VERTEX_COUNT; j++) {
            if (graph[i][j] == 1) {
                printf("%d ", colors[i]);
            } else {
                printf("-1 ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_graph();
    generate_edges();
    color_graph();
    print_graph();
    return 0;
}