//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTEX 100
#define MAX_COLOR 100

int graph[MAX_VERTEX][MAX_VERTEX] = {
    {0, 1, 1, 0, 0},
    {1, 0, 1, 1, 0},
    {1, 1, 0, 1, 1},
    {0, 1, 1, 0, 0},
    {0, 0, 1, 0, 0}
};

int color[MAX_VERTEX];
int valid_color[MAX_VERTEX];

void init() {
    for (int i = 0; i < MAX_VERTEX; i++) {
        color[i] = -1;
        valid_color[i] = 1;
    }
}

int isValidColor(int v, int c) {
    if (graph[v][c] == 1)
        return 0;
    for (int i = 0; i < MAX_VERTEX; i++) {
        if (graph[v][i] == 1 && color[i] == c)
            return 0;
    }
    return 1;
}

void assignColor(int v, int c) {
    color[v] = c;
    for (int i = 0; i < MAX_VERTEX; i++) {
        if (graph[v][i] == 1 && color[i] == -1) {
            color[i] = c;
        }
    }
}

void backtrack(int v, int c) {
    if (v == MAX_VERTEX) {
        for (int i = 0; i < MAX_VERTEX; i++) {
            printf("%d ", color[i]);
        }
        printf("\n");
        return;
    }
    for (int i = 1; i <= MAX_COLOR; i++) {
        if (valid_color[i] && isValidColor(v, i)) {
            valid_color[i] = 0;
            assignColor(v, i);
            backtrack(v + 1, 0);
            valid_color[i] = 1;
        }
    }
}

int main() {
    init();
    backtrack(0, 0);
    return 0;
}