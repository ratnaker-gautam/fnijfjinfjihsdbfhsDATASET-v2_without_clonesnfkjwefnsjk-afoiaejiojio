//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define MAX_COLOR 6
#define INF 999

int graph[V][V] = {{0, 3, 2, 0, 0, 0, 0, 0, 0},
                   {3, 0, 4, 0, 0, 0, 0, 0, 0},
                   {2, 4, 0, 1, 2, 0, 2, 0, 0},
                   {0, 0, 1, 0, 2, 2, 0, 1, 0},
                   {0, 0, 2, 2, 0, 3, 0, 0, 0},
                   {0, 0, 0, 2, 3, 0, 2, 1, 0},
                   {0, 0, 2, 0, 0, 2, 0, 2, 0},
                   {0, 0, 0, 1, 0, 1, 2, 0, 2},
                   {0, 0, 0, 0, 1, 0, 0, 2, 2}};

void print_solution(int n, int color[]);

int min_color(int color[], int v);

int main() {
    int i, j, k, min_color;
    int color[V] = {0};

    srand(time(NULL));

    for (k = 0; k < MAX_COLOR; k++) {
        for (i = 0; i < V; i++) {
            color[i] = rand() % MAX_COLOR;
        }
        printf("Solution %d:\n", k + 1);
        print_solution(V, color);
    }

    return 0;
}

void print_solution(int n, int color[]) {
    int i, j;

    printf("Vertex\tColor\n");
    for (i = 0; i < n; i++) {
        printf("%d\t\t%d\n", i, color[i]);
    }
}

int min_color(int color[], int v) {
    int i, min = INF;

    for (i = 0; i < v; i++) {
        if (color[i] < min) {
            min = color[i];
        }
    }

    return min;
}