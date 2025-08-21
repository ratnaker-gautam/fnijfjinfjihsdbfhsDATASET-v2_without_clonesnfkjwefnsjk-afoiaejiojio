//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

int main() {
    int V = 5;
    int E = 8;
    int **adj = malloc(V * sizeof(int*));
    int *colors = malloc(V * sizeof(int));

    // Create adjacency list
    for (int i = 0; i < V; i++) {
        adj[i] = malloc(V * sizeof(int));
    }

    // Add edges
    adj[0][1] = 1;
    adj[0][2] = 1;
    adj[0][3] = 1;
    adj[0][4] = 1;
    adj[1][0] = 1;
    adj[1][2] = 1;
    adj[2][0] = 1;
    adj[2][1] = 1;
    adj[2][3] = 1;
    adj[2][4] = 1;
    adj[3][0] = 1;
    adj[3][1] = 1;
    adj[3][2] = 1;
    adj[4][0] = 1;
    adj[4][1] = 1;
    adj[4][2] = 1;

    // Define function to check if graph is 4-colorable
    bool is_4_colorable(int **adj, int *colors, int V, int E) {
        int n = V - 1;
        int *color_count = calloc(n, sizeof(int));

        for (int i = 0; i < V; i++) {
            color_count[colors[i]]++;
        }

        for (int i = 1; i < n; i++) {
            if (color_count[i] > 0) {
                return false;
            }
        }

        return true;
    }

    // Initialize color array
    for (int i = 0; i < V; i++) {
        colors[i] = 0;
    }

    // Try different colors
    int color = 1;
    while (is_4_colorable(adj, colors, V, E) == false) {
        color++;
        for (int i = 0; i < V; i++) {
            colors[i] = color;
        }
    }

    // Print result
    printf("The graph is %s-colorable\n", (is_4_colorable(adj, colors, V, E)? "4" : "not"));

    // Free memory
    for (int i = 0; i < V; i++) {
        free(adj[i]);
    }
    free(adj);
    free(colors);

    return 0;
}