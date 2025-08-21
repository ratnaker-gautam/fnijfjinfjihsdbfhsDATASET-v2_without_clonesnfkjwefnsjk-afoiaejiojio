//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define N 1000
#define MAX_COLOR 6

int graph[V][V] = {
    {0, 2, 0, 0, 0, 0, 0, 0, 0},
    {2, 0, 3, 0, 0, 0, 0, 0, 0},
    {0, 3, 0, 4, 0, 0, 0, 0, 0},
    {0, 0, 4, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 2, 0},
    {0, 0, 0, 0, 0, 0, 2, 0, 3},
    {0, 0, 0, 0, 0, 0, 0, 3, 0}
};

int color[V] = {0};
int min_color = 1;

void check(int v, int c) {
    color[v] = c;
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == 0) {
            if (c == 1) {
                color[i] = 2;
            } else if (c == 2) {
                color[i] = 1;
            } else {
                for (int j = 3; j <= MAX_COLOR; j++) {
                    if (j % 2 == 1 && i % 2 == 0 && v % 2 == 0) {
                        color[i] = j;
                        break;
                    } else if (j % 2 == 0 && i % 2 == 1 && v % 2 == 1) {
                        color[i] = j;
                        break;
                    }
                }
            }
        }
    }
}

void color_graph() {
    int v = 0;
    while (v < V) {
        int u = rand() % V;
        if (color[u] == 0) {
            check(u, min_color);
            min_color++;
            v++;
        }
    }
}

int main() {
    srand(time(NULL));
    color_graph();
    printf("Vertex\tColor\n");
    for (int i = 0; i < V; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
    return 0;
}