//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define WHITE 0
#define GRAY 1
#define BLACK 2

int graph[MAX][MAX];
int color[MAX];

void init_graph(void) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            graph[i][j] = (rand() % 2)? 1 : 0;
        }
    }
}

void print_graph(void) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (graph[i][j]) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void color_graph(int node) {
    int i, j;
    color[node] = GRAY;
    for (i = 0; i < MAX; i++) {
        if (graph[node][i]) {
            if (color[i] == WHITE) {
                color_graph(i);
            }
        }
    }
    color[node] = BLACK;
}

int main(void) {
    int i, j;
    srand(time(NULL));
    init_graph();
    print_graph();
    for (i = 0; i < MAX; i++) {
        if (color[i] == WHITE) {
            color_graph(i);
        }
    }
    printf("\n");
    return 0;
}