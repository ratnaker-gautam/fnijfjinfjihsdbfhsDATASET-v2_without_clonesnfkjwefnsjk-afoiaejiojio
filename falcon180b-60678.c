//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000

int graph[MAX_NODES][MAX_NODES];
int n, m;
int colors[MAX_NODES];
int num_colors;

void init_graph() {
    n = rand() % MAX_NODES + 1;
    m = rand() % n + 1;
    printf("Graph with %d nodes and %d edges\n", n, m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void init_colors() {
    num_colors = rand() % 10 + 1;
    printf("Using %d colors\n", num_colors);

    for (int i = 0; i < n; i++) {
        colors[i] = rand() % num_colors;
    }
}

void print_colors() {
    printf("Colors: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int is_valid_color(int node, int color) {
    for (int i = 0; i < n; i++) {
        if (graph[node][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

void color_node(int node) {
    int color = rand() % num_colors;

    while (!is_valid_color(node, color)) {
        color = rand() % num_colors;
    }

    colors[node] = color;
}

void color_graph() {
    for (int i = 0; i < n; i++) {
        color_node(i);
    }
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j]) {
                printf("%d ", colors[i]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_graph();
    init_colors();
    color_graph();
    print_colors();
    print_graph();

    return 0;
}