//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define N 10

int graph[V][V] = {
    {0, 1, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 1, 0}
};

void printSolution(int color[V]) {
    for (int i = 0; i < V; i++) {
        printf("Node %d is colored with %d\n", i, color[i]);
    }
}

int isSafe(int graph[V][V], int color[V], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

int graphColoring(int graph[V][V], int color[V]) {
    int start = 0;
    while (start < V) {
        int c = rand() % N;
        if (isSafe(graph, color, start, c)) {
            color[start] = c;
            start++;
        }
    }
    return 1;
}

int main() {
    int color[V] = {0};
    int result = graphColoring(graph, color);
    if (result == 1) {
        printf("The graph can be colored with %d colors.\n", N);
        printSolution(color);
    } else {
        printf("The graph cannot be colored with %d colors.\n", N);
    }
    return 0;
}