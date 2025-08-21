//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define VERTEX_NUM 9
#define COLOR_NUM 3
#define MAX_ITER 1000

int graph[VERTEX_NUM][VERTEX_NUM];
int color[VERTEX_NUM];
int iter = 0;

bool is_valid(int v, int c) {
    for (int i = 0; i < VERTEX_NUM; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

void color_graph(int v) {
    int c = 0;
    while (!is_valid(v, c)) {
        c++;
        if (c == COLOR_NUM) {
            printf("Failed to color graph\n");
            exit(1);
        }
    }
    color[v] = c;
    for (int i = 0; i < VERTEX_NUM; i++) {
        if (graph[v][i]) {
            color_graph(i);
        }
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < VERTEX_NUM; i++) {
        for (int j = 0; j < VERTEX_NUM; j++) {
            graph[i][j] = rand() % 2;
        }
        color[i] = -1;
    }
    for (int i = 0; i < VERTEX_NUM; i++) {
        if (color[i] == -1) {
            color_graph(i);
        }
    }
    printf("Graph colored with %d colors\n", iter);
    return 0;
}