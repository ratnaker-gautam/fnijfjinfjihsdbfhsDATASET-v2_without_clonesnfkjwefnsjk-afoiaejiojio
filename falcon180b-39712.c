//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define VERTEX_COUNT 10
#define EDGE_COUNT 20
#define COLOR_COUNT 7

int vertices[VERTEX_COUNT];
int colors[COLOR_COUNT];
int color_count;
int vertex_count;

void initialize_colors() {
    for (int i = 0; i < COLOR_COUNT; i++) {
        colors[i] = i;
    }
}

void print_colors() {
    for (int i = 0; i < COLOR_COUNT; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int is_valid_color(int color) {
    for (int i = 0; i < vertex_count; i++) {
        if (vertices[i] == color) {
            return 0;
        }
    }
    return 1;
}

void color_graph() {
    for (int i = 0; i < VERTEX_COUNT; i++) {
        vertices[i] = rand() % COLOR_COUNT;
    }
    for (int i = 0; i < VERTEX_COUNT; i++) {
        if (!is_valid_color(vertices[i])) {
            vertices[i] = rand() % COLOR_COUNT;
        }
    }
    print_colors();
}

int main() {
    srand(time(NULL));

    initialize_colors();
    color_graph();

    return 0;
}