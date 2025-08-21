//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// graph coloring problem
// given a graph with n vertices and m edges, color the vertices with k colors
// such that no two adjacent vertices have the same color
// return the number of valid colorings

int graph_coloring(int n, int m, int k) {
    // adjacency matrix
    int adj[n][n];

    // color array
    int color[n];

    // initialize adjacency matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
    }

    // initialize color array
    for (int i = 0; i < n; i++) {
        color[i] = 0;
    }

    // read input graph
    int u, v;
    for (int i = 0; i < m; i++) {
        scanf("%d %d", &u, &v);
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    // initialize random seed
    srand(time(NULL));

    // color the graph
    int num_colorings = 0;
    for (int i = 0; i < n; i++) {
        // try all possible colors for vertex i
        for (int j = 0; j < k; j++) {
            // check if color j is valid for vertex i
            int valid = 1;
            for (int l = 0; l < n; l++) {
                if (adj[i][l] && color[l] == j) {
                    valid = 0;
                    break;
                }
            }

            // if color j is valid, assign it to vertex i
            if (valid) {
                color[i] = j;
                break;
            }
        }

        // if no valid color found, graph is not colorable
        if (color[i] == 0) {
            return 0;
        }
    }

    // count the number of valid colorings
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (adj[i][j] && color[i] == color[j]) {
                num_colorings++;
            }
        }
    }

    return num_colorings;
}

int main() {
    // input number of vertices, edges, and colors
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);

    // solve graph coloring problem
    int num_colorings = graph_coloring(n, m, k);

    // print number of valid colorings
    printf("%d\n", num_colorings);

    return 0;
}