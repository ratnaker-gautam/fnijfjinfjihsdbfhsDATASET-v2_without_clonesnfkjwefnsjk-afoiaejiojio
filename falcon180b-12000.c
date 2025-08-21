//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define MAX_COLOR 7

int graph[N][N];
int ncolors = 0;
int color[N][N];

void init_graph() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void print_color() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", color[i][j]);
        }
        printf("\n");
    }
}

void color_graph(int x, int y, int c) {
    int i, j;
    color[x][y] = c;
    for (i = 0; i < N; i++) {
        if (graph[x][i] == 1 && color[i][y] == -1) {
            color_graph(i, y, c + 1);
        }
    }
    for (i = 0; i < N; i++) {
        if (graph[i][y] == 1 && color[x][i] == -1) {
            color_graph(x, i, c + 1);
        }
    }
}

int main() {
    srand(time(NULL));
    init_graph();
    print_graph();
    color_graph(0, 0, 0);
    print_color();
    return 0;
}