//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 7

typedef struct {
    int node;
    int color;
} Edge;

Edge edges[MAX_NODES][MAX_NODES];
int num_edges;

int color_count[MAX_COLORS];
int color_map[MAX_NODES];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = 0; j < MAX_NODES; j++) {
            if (i!= j && rand() % 2 == 0) {
                edges[i][j].node = j;
                edges[i][j].color = rand() % MAX_COLORS;
                num_edges++;
            }
        }
    }
}

void print_solution(int node, int color) {
    printf("Node %d: %d\n", node, color);
}

void backtrack(int node, int color) {
    if (node == -1) {
        return;
    }

    int next_color = color + 1;
    while (next_color <= MAX_COLORS && color_count[next_color] == 0) {
        next_color++;
    }

    if (next_color > MAX_COLORS) {
        backtrack(node - 1, 1);
    } else {
        color_map[node] = next_color;
        color_count[next_color]++;
        backtrack(node - 1, next_color);
        color_count[next_color]--;
    }
}

int main() {
    init();

    int start_node = 0;
    int num_colors = 0;

    for (int i = 0; i < MAX_COLORS; i++) {
        if (color_count[i] > 0) {
            num_colors++;
        }
    }

    if (num_colors < MAX_COLORS) {
        printf("Not enough colors!\n");
        return 1;
    }

    backtrack(start_node, 1);

    for (int i = 0; i < MAX_NODES; i++) {
        print_solution(i, color_map[i]);
    }

    return 0;
}