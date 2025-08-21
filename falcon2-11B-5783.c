//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to perform graph coloring using greedy algorithm
void graph_coloring(int graph[][7], int n) {
    int colors[7];
    int i, j, k, color, index;
    memset(colors, 0, sizeof(colors));

    // Initialize all colors as 0
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            colors[graph[i][j]] = 0;
        }
    }

    // Find the minimum color used in the graph
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (colors[graph[i][j]] == 0) {
                colors[graph[i][j]] = 1;
                break;
            }
        }
    }

    printf("Minimum color used in the graph: %d\n", colors[0]);

    // Recursive call to perform graph coloring
    for (i = 1; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (colors[graph[i][j]] == 0) {
                colors[graph[i][j]] = i;
                for (k = 0; k < n; k++) {
                    if (graph[i][k]!= j && colors[graph[i][k]] == 0) {
                        colors[graph[i][k]] = i;
                    }
                }
            }
        }
    }

    printf("Coloring result:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", colors[graph[i][j]]);
        }
        printf("\n");
    }
}

// Driver program to test graph coloring
int main() {
    int graph[][7] = {{0, 1, 2, 0, 0, 0, 0},
                      {1, 0, 1, 1, 0, 0, 0},
                      {2, 1, 0, 0, 1, 0, 0},
                      {0, 1, 0, 1, 0, 1, 0},
                      {0, 0, 1, 0, 0, 1, 0},
                      {0, 0, 0, 1, 1, 0, 0},
                      {0, 0, 0, 0, 0, 0, 1}};
    int n = 7;

    graph_coloring(graph, n);

    return 0;
}