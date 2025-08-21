//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: artistic
// Artistic C Graph Coloring Problem Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print the graph
void printGraph(int graph[10][10], int n) {
    printf("\nGraph:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a given color is valid for a vertex
int isValidColor(int graph[10][10], int color, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] == color) {
                count++;
            }
        }
    }
    return count == 0;
}

// Function to perform graph coloring
int graphColoring(int graph[10][10], int n) {
    int color[n], i, j, k;
    for (i = 0; i < n; i++) {
        color[i] = 1;
    }
    int count = 0;
    while (count < n) {
        for (i = 0; i < n; i++) {
            if (color[i] == 1) {
                for (j = 0; j < n; j++) {
                    if (isValidColor(graph, i, n)) {
                        color[i] = j + 1;
                        count++;
                    }
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (color[i] == 1) {
            color[i] = -1;
        }
    }
    return count;
}

int main() {
    int graph[10][10] = {
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 0, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
    };
    int n = 9;
    int count = graphColoring(graph, n);
    printf("Number of colors used: %d\n", count);
    return 0;
}