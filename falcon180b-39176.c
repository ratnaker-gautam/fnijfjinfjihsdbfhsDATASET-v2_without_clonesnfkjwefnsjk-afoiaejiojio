//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define MAX_COLOR 7

int graph[V][V] = {{0, 1, 1, 0, 0, 0, 0, 0, 0},
                  {1, 0, 1, 0, 0, 0, 0, 0, 0},
                  {1, 1, 0, 1, 0, 0, 0, 0, 0},
                  {0, 0, 1, 0, 1, 1, 0, 0, 0},
                  {0, 0, 1, 1, 0, 1, 0, 0, 0},
                  {0, 0, 0, 1, 1, 0, 1, 0, 0},
                  {0, 0, 0, 0, 1, 1, 0, 1, 0},
                  {0, 0, 0, 0, 0, 1, 1, 1, 0},
                  {0, 0, 0, 0, 0, 0, 1, 1, 1}};

int color[V] = {0, 0, 0, 0, 0, 0, 0, 0, 0};

void print_solution(int color[V]) {
    printf("Vertex   Color\n");
    for (int v = 0; v < V; v++) {
        printf("%d %d\n", v, color[v]);
    }
}

int is_safe(int color[V], int v, int c) {
    int i;

    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c)
            return 0;
    }
    return 1;
}

void backtrack(int color[V], int v, int c, int k) {
    if (k == V) {
        print_solution(color);
        exit(0);
    }

    int i;
    for (i = 1; i <= MAX_COLOR; i++) {
        if (is_safe(color, v, i)) {
            color[v] = i;
            backtrack(color, v + 1, 1, k + 1);
        }
    }
}

int main() {
    srand(time(NULL));
    int color[V] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    backtrack(color, 0, 1, 0);
    return 0;
}