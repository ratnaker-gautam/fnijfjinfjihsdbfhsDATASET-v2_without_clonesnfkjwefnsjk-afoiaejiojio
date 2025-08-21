//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define NUM_VERTICES 6
#define NUM_COLORS 4

int graph[NUM_VERTICES][NUM_VERTICES] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 1, 1, 0, 0},
    {1, 1, 0, 0, 1, 0},
    {0, 1, 0, 0, 1, 1},
    {0, 0, 1, 1, 0, 1},
    {0, 0, 1, 0, 1, 0}
};

int colors[NUM_VERTICES];

int is_valid_color(int vertex, int color) {
    for (int i = 0; i < vertex; i++) {
        if (colors[i] == color || graph[i][vertex] == 1) {
            return 0;
        }
    }
    return 1;
}

int color_graph() {
    for (int i = 0; i < NUM_VERTICES; i++) {
        colors[i] = -1;
    }
    int num_colors_used = 0;
    for (int i = 0; i < NUM_VERTICES; i++) {
        if (colors[i] == -1) {
            int color = i;
            while (!is_valid_color(i, color)) {
                color++;
                if (color == NUM_COLORS) {
                    color = 0;
                }
            }
            colors[i] = color;
            num_colors_used++;
        }
    }
    return num_colors_used;
}

int main() {
    int num_colors_used = color_graph();
    printf("The minimum number of colors used is %d\n", num_colors_used);
    return 0;
}