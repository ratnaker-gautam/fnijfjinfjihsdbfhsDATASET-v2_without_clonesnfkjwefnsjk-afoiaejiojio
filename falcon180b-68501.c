//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 9
#define MAX_COLOR 10

int graph[V][V] = { { 0, 1, 1, 0, 1, 0, 0, 1, 0 },
                    { 1, 0, 1, 1, 0, 0, 0, 0, 1 },
                    { 1, 1, 0, 1, 1, 0, 0, 1, 1 },
                    { 0, 1, 1, 0, 0, 1, 1, 0, 0 },
                    { 1, 0, 1, 0, 0, 1, 0, 1, 0 },
                    { 0, 0, 0, 1, 1, 0, 1, 0, 1 },
                    { 0, 0, 0, 1, 0, 1, 0, 1, 0 },
                    { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
                    { 0, 1, 1, 0, 0, 1, 0, 1, 0 } };

int color[V] = { -1 };

void printSolution(int v) {
    printf("\nVertex   Color\n");
    for (int i = 0; i < V; i++) {
        printf("%d \t\t %d\n", i, color[i]);
    }
}

void findColor(int v, int c, int k) {
    if (color[v] == -1) {
        color[v] = c;
        for (int i = 0; i < V; i++) {
            if (graph[v][i] == 1 && color[i] == -1) {
                findColor(i, c, k);
            } else if (graph[v][i] == 1 && color[i]!= c && color[i]!= k) {
                printf("\nNo solution exists");
                exit(0);
            }
        }
    } else if (color[v]!= c && color[v]!= k) {
        printf("\nNo solution exists");
        exit(0);
    }
}

int main() {
    int c = 0;
    for (int i = 0; i < V; i++) {
        if (color[i] == -1) {
            findColor(i, c++, -1);
        }
    }
    printf("\nColor of each vertex:");
    printSolution(V);
    return 0;
}