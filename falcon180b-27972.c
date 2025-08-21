//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define V 9
#define C 4

int graph[V][V] = {
    {0, 1, 1, 0, 0},
    {1, 0, 1, 1, 0},
    {1, 1, 0, 1, 1},
    {0, 1, 1, 0, 1},
    {0, 0, 1, 1, 0},
    {1, 1, 1, 0, 1},
    {1, 0, 1, 1, 1},
    {0, 1, 1, 0, 1},
    {1, 1, 0, 1, 0}
};

int color[V] = {0};

bool check(int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c)
            return false;
    }
    return true;
}

void color_graph(int v, int c) {
    color[v] = c;
    for (int i = 0; i < V; i++) {
        if (graph[v][i] &&!color[i]) {
            int nc = 1;
            while (!check(i, nc))
                nc++;
            color_graph(i, nc);
        }
    }
}

int main() {
    srand(time(NULL));
    int start_vertex = rand() % V;
    int colors[C] = {1, 2, 3, 4};
    for (int i = 0; i < C; i++) {
        int c = colors[i];
        color_graph(start_vertex, c);
        printf("Vertex %d colored with %d\n", start_vertex, c);
    }
    return 0;
}