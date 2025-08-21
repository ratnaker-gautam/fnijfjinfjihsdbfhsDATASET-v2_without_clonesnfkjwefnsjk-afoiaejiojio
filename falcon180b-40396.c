//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define C 3

int graph[V][V] = {
    {0, 1, 1, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 1, 0, 0, 0, 0, 0},
    {1, 1, 0, 1, 1, 0, 0, 0, 0},
    {0, 1, 1, 0, 1, 1, 0, 0, 0},
    {0, 0, 1, 1, 0, 1, 1, 0, 0},
    {0, 0, 1, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 1, 1, 0, 1, 1},
    {0, 0, 0, 0, 1, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 1, 1, 1, 0}
};

void printSolution(int sol[V]) {
    printf("Vertex \t Color\n");
    for (int v = 0; v < V; v++) {
        printf("%d \t %d\n", v, sol[v]);
    }
}

int isSafe(int v, int c, int sol[V]) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && sol[i] == c) {
            return 0;
        }
    }
    return 1;
}

void backtrack(int sol[V], int v, int c) {
    if (v == V) {
        printSolution(sol);
        return;
    }
    for (int c_val = 1; c_val <= C; c_val++) {
        if (isSafe(v, c_val, sol)) {
            sol[v] = c_val;
            backtrack(sol, v + 1, c_val);
        }
    }
}

int main() {
    int sol[V];
    srand(time(NULL));
    for (int i = 0; i < V; i++) {
        sol[i] = rand() % C + 1;
    }
    backtrack(sol, 0, 1);
    return 0;
}