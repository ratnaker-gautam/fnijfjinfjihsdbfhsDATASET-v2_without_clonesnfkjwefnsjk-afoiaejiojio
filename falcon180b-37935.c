//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTEX 100
#define MAX_COLOR 7

int graph[MAX_VERTEX][MAX_VERTEX] = {0};
int color[MAX_VERTEX] = {0};

void init_graph() {
    int i, j;
    for (i = 0; i < MAX_VERTEX; i++) {
        for (j = 0; j < MAX_VERTEX; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < MAX_VERTEX; i++) {
        for (j = 0; j < MAX_VERTEX; j++) {
            if (graph[i][j]) {
                printf("%d -- %d\n", i, j);
            }
        }
    }
}

int check_color(int v, int c) {
    int i;
    for (i = 0; i < MAX_VERTEX; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

void color_vertex(int v, int c) {
    color[v] = c;
}

int main() {
    srand(time(NULL));
    init_graph();
    int i, j, k;
    for (i = 0; i < MAX_VERTEX; i++) {
        if (!color[i]) {
            for (j = 0; j < MAX_COLOR; j++) {
                if (check_color(i, j)) {
                    color_vertex(i, j);
                    break;
                }
            }
        }
    }
    for (i = 0; i < MAX_VERTEX; i++) {
        for (j = 0; j < MAX_VERTEX; j++) {
            if (graph[i][j]) {
                for (k = 0; k < MAX_COLOR; k++) {
                    if (color[i] == k && color[j] == k) {
                        printf("Conflict found between vertex %d and %d\n", i, j);
                        return -1;
                    }
                }
            }
        }
    }
    printf("Graph colored successfully\n");
    return 0;
}