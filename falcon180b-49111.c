//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define V 9

int graph[V][V] = {
    {0, 1, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 1, 1}
};

void printSolution(int color[V]) {
    printf("\nVertex   Color\n");
    for (int v = 0; v < V; v++)
        printf("%d \t\t %d\n", v, color[v]);
}

bool isSafe(int color[V], int v, int c, int x, int y) {
    if (x == y)
        return true;

    int count = 0;
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c && (i!= x && i!= y))
            count++;
    }

    return count == 0;
}

void backtrack(int color[V], int v, int c) {
    if (v == V) {
        printSolution(color);
        exit(0);
    }

    for (int c_prime = 1; c_prime <= V; c_prime++) {
        if (isSafe(color, v, c, -1, -1)) {
            color[v] = c_prime;
            backtrack(color, v + 1, c_prime);
        }
    }
}

int main() {
    srand(time(0));
    int color[V] = {0};
    backtrack(color, 0, 1);
    return 0;
}