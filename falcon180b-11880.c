//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 6

int num_vertices;
int graph[MAX_VERTICES][MAX_VERTICES];
int colors[MAX_VERTICES];
int num_colors;

void init_graph() {
    num_vertices = rand() % MAX_VERTICES + 1;
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void print_graph() {
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void print_colors() {
    for (int i = 0; i < num_vertices; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

void color_graph(int v) {
    for (int i = 0; i < num_vertices; i++) {
        if (graph[v][i] == 1) {
            for (int j = 0; j < num_colors; j++) {
                if (colors[i]!= j) {
                    colors[v] = j;
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_graph();
    print_graph();
    num_colors = rand() % MAX_COLORS + 1;
    for (int i = 0; i < num_vertices; i++) {
        colors[i] = rand() % num_colors;
    }
    print_colors();
    for (int i = 0; i < num_vertices; i++) {
        color_graph(i);
    }
    for (int i = 0; i < num_vertices; i++) {
        printf("Vertex %d is colored %d\n", i, colors[i]);
    }
    return 0;
}