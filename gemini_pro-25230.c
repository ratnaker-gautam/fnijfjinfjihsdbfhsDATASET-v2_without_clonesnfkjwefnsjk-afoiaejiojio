//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

// Graph Coloring Problem

// Function to check if the color is safe for the vertex
int isSafe(int graph[][10], int color[], int v, int c) {
    for (int i = 0; i < v; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

// Function to find the minimum number of colors required to color the graph
int findMinColors(int graph[][10], int v) {
    int color[v];
    int minColors = 1;
    for (int i = 0; i < v; i++) {
        color[i] = 0;
    }
    for (int i = 0; i < v; i++) {
        if (color[i] == 0) {
            minColors++;
            for (int j = 0; j < v; j++) {
                if (graph[i][j]) {
                    if (isSafe(graph, color, j, color[i])) {
                        color[j] = color[i];
                    }
                }
            }
        }
    }
    return minColors;
}

// Driver code
int main() {
    int graph[][10] = {
        {0, 1, 0, 0, 0},
        {1, 0, 1, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 1},
        {0, 0, 0, 1, 0}
    };
    int v = 5;
    int minColors = findMinColors(graph, v);
    printf("The minimum number of colors required is %d\n", minColors);
    return 0;
}