//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define MAX_COLOR 6

int graph[V][V] = {
    {0, 1, 1, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 1, 0, 0, 0, 0, 0},
    {1, 1, 0, 1, 1, 0, 0, 0, 0},
    {0, 1, 1, 0, 1, 1, 0, 0, 0},
    {0, 0, 1, 1, 0, 1, 1, 0, 0},
    {0, 0, 0, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 1, 1, 0, 1, 1},
    {0, 0, 0, 0, 0, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 0}
};

int color[V];

void init_color(int start) {
    for (int i = start; i < MAX_COLOR; i++) {
        color[i] = i;
    }
}

int is_safe(int v, int c, int x) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c)
            return 0;
        if (graph[v][i] == 1 && color[i] == x)
            return 0;
    }
    return 1;
}

void color_graph(int v) {
    for (int i = 0; i < V; i++) {
        if (color[i] == -1) {
            int c = 0;
            while (c < MAX_COLOR &&!is_safe(i, c, -1)) {
                c++;
            }
            color[i] = c;
            for (int j = 0; j < V; j++) {
                if (graph[i][j] == 1) {
                    int nc = 0;
                    while (nc < MAX_COLOR &&!is_safe(j, nc, i)) {
                        nc++;
                    }
                    color[j] = nc;
                }
            }
        }
    }
}

void print_solution(int v) {
    printf("Vertex\tColor\n");
    for (int i = 0; i < V; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
}

int main() {
    srand(time(NULL));
    int start_vertex = rand() % V;
    init_color(start_vertex);
    color_graph(start_vertex);
    print_solution(V);
    return 0;
}