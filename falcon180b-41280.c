//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 6

int adj_matrix[MAX_VERTICES][MAX_VERTICES];
int colors[MAX_VERTICES];
int num_colors;

void init_graph() {
    int i, j, k;
    for (i = 0; i < MAX_VERTICES; i++) {
        for (j = 0; j < MAX_VERTICES; j++) {
            adj_matrix[i][j] = 0;
        }
    }
    srand(time(NULL));
    for (i = 0; i < MAX_VERTICES; i++) {
        colors[i] = rand() % MAX_COLORS;
    }
    num_colors = MAX_COLORS;
}

void print_graph() {
    int i, j;
    for (i = 0; i < MAX_VERTICES; i++) {
        for (j = 0; j < MAX_VERTICES; j++) {
            if (adj_matrix[i][j] == 1) {
                printf("%d -- %d\n", i, j);
            }
        }
    }
}

void print_colors() {
    int i;
    for (i = 0; i < MAX_VERTICES; i++) {
        printf("%d: %d\n", i, colors[i]);
    }
}

int is_valid_color(int vertex, int color) {
    int i;
    for (i = 0; i < MAX_VERTICES; i++) {
        if (adj_matrix[vertex][i] == 1 && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

void color_graph() {
    int i, j;
    for (i = 0; i < MAX_VERTICES; i++) {
        colors[i] = rand() % num_colors;
    }
    num_colors = MAX_COLORS;
    while (1) {
        int valid_colors = 0;
        for (i = 0; i < MAX_VERTICES; i++) {
            if (is_valid_color(i, colors[i])) {
                valid_colors++;
            }
        }
        if (valid_colors == MAX_VERTICES) {
            printf("Graph colored successfully!\n");
            break;
        }
        for (i = 0; i < MAX_VERTICES; i++) {
            if (!is_valid_color(i, colors[i])) {
                int k;
                for (k = 0; k < MAX_COLORS; k++) {
                    if (is_valid_color(i, k)) {
                        colors[i] = k;
                        break;
                    }
                }
            }
        }
    }
}

int main() {
    int i, j, k;
    init_graph();
    printf("Initial Graph:\n");
    print_graph();
    printf("Initial Colors:\n");
    print_colors();
    color_graph();
    printf("Final Graph:\n");
    print_graph();
    printf("Final Colors:\n");
    print_colors();
    return 0;
}