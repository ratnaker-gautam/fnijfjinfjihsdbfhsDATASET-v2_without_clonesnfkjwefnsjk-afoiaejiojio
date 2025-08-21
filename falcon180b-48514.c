//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

int graph[MAX_NODES][MAX_NODES] = {0};
int colors[MAX_NODES] = {0};

void init_graph() {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        for (j = 0; j < MAX_NODES; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        for (j = 0; j < MAX_NODES; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void color_node(int node) {
    int color = rand() % MAX_COLORS;
    while (colors[node] == color) {
        color = rand() % MAX_COLORS;
    }
    colors[node] = color;
}

void print_colors() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int main() {
    int i, j;
    srand(time(NULL));
    init_graph();
    printf("Graph:\n");
    print_graph();
    printf("Colors:\n");
    for (i = 0; i < MAX_NODES; i++) {
        color_node(i);
        print_colors();
    }
    return 0;
}