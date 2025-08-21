//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 6
#define MAX_COLOR 7

bool graph[N][N] = {
    {false, true, false, false, true, false},
    {true, false, false, true, false, false},
    {false, false, false, false, false, true},
    {false, true, true, false, false, false},
    {false, false, true, false, false, false},
    {false, false, false, false, false, false}
};

int color[N];

void initialize(int n) {
    for (int i = 0; i < n; i++) {
        color[i] = -1;
    }
}

bool isValid(int v, int c) {
    if (color[v] == -1 || color[v] == c) {
        return true;
    }
    return false;
}

void assignColor(int v, int c) {
    color[v] = c;
}

bool colorGraph(int v) {
    if (v >= N) {
        return true;
    }
    int c;
    for (c = 1; c <= MAX_COLOR; c++) {
        if (isValid(v, c)) {
            assignColor(v, c);
            if (!colorGraph(v + 1)) {
                return false;
            }
        }
    }
    return true;
}

void printGraph(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j]) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initialize(N);
    if (colorGraph(0)) {
        printf("Graph coloring is possible\n");
    } else {
        printf("Graph coloring is not possible\n");
    }
    printGraph(N);
    return 0;
}