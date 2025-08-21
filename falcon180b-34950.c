//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define VERTEX_NUM 20
#define COLOR_NUM 10
#define MAX_ITER 100

int graph[VERTEX_NUM][VERTEX_NUM] = {0};
int color[VERTEX_NUM] = {0};
int iter = 0;
int result = 0;

void init_graph() {
    int i, j, count = 0;
    for (i = 0; i < VERTEX_NUM; i++) {
        for (j = 0; j < VERTEX_NUM; j++) {
            if (i!= j) {
                graph[i][j] = 1;
                count++;
            }
        }
    }
    printf("Vertex Count: %d\n", VERTEX_NUM);
    printf("Edge Count: %d\n", count);
}

void print_result() {
    printf("Result: ");
    if (result == 1) {
        printf("Success\n");
    } else {
        printf("Fail\n");
    }
}

int is_valid(int v, int c) {
    int i;
    for (i = 0; i < VERTEX_NUM; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

void color_vertex(int v, int c) {
    color[v] = c;
    iter++;
}

void backtrack(int v, int c) {
    int i;
    color_vertex(v, c);
    if (v == VERTEX_NUM - 1) {
        result = 1;
        return;
    }
    for (i = 0; i < VERTEX_NUM; i++) {
        if (graph[v][i] == 1 && color[i] == 0) {
            color_vertex(i, c + 1);
            if (is_valid(i, c + 1)) {
                backtrack(i, c + 1);
            } else {
                color_vertex(i, 0);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_graph();
    backtrack(0, 1);
    print_result();
    return 0;
}