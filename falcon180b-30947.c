//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define VERTEX_COUNT 100
#define COLOR_COUNT 10

typedef struct {
    int vertex;
    int color;
} Edge;

Edge edges[VERTEX_COUNT][COLOR_COUNT];

int colorCounts[COLOR_COUNT];

bool isValid(int vertex, int color) {
    for (int i = 0; i < vertex; i++) {
        if (edges[i][color].vertex == vertex || edges[vertex][color].vertex == i) {
            return false;
        }
    }
    return true;
}

void backtrack(int vertex, int color) {
    if (vertex == VERTEX_COUNT - 1) {
        return;
    }

    for (int i = 0; i < COLOR_COUNT; i++) {
        if (isValid(vertex, i) && colorCounts[i] < colorCounts[color]) {
            edges[vertex][i].vertex = edges[vertex][color].vertex;
            edges[edges[vertex][i].vertex][i].vertex = vertex;
            colorCounts[i]++;
            colorCounts[color]--;
            backtrack(vertex + 1, i);
            colorCounts[i]--;
            colorCounts[color]++;
            edges[vertex][i].vertex = -1;
            edges[edges[vertex][i].vertex][i].vertex = -1;
        }
    }
}

int main() {
    int i, j;
    for (i = 0; i < VERTEX_COUNT; i++) {
        for (j = 0; j < COLOR_COUNT; j++) {
            edges[i][j].vertex = -1;
        }
    }

    int a, b, c;
    scanf("%d %d %d", &a, &b, &c);
    edges[0][0].vertex = b;
    edges[b][0].vertex = 0;
    colorCounts[0] = 2;

    backtrack(1, 0);

    printf("The minimum number of colors required is %d\n", VERTEX_COUNT - colorCounts[0]);

    return 0;
}