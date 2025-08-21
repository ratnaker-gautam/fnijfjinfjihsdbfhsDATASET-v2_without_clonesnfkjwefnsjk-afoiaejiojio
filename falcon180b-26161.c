//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define V 9
#define INF 9999999

int graph[V][V];
int parent[V];
int color[V];
int min_colors = 0;

void initialize() {
    int i, j;
    for(i = 0; i < V; i++) {
        for(j = 0; j < V; j++) {
            graph[i][j] = (i == j)? 0 : INF;
        }
        parent[i] = -1;
        color[i] = -1;
    }
}

void find_min_colors(int v) {
    int u, i, j;
    for(i = 0; i < V; i++) {
        if(graph[v][i]!= INF && color[i] == -1) {
            color[i] = color[v] + 1;
            parent[i] = v;
            find_min_colors(i);
        }
    }
}

int main() {
    initialize();

    // Color the first vertex
    color[0] = 0;
    find_min_colors(0);

    // Print the minimum number of colors required
    printf("Minimum number of colors required: %d\n", min_colors);

    // Print the final coloring
    for(int i = 0; i < V; i++) {
        printf("%d is colored with %d\n", i, color[i]);
    }

    return 0;
}