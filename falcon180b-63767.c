//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 9
#define INF INT_MAX

int adj[V][V];
int dist[V];
int parent[V];
int color[V];

void initDist() {
    for(int i=0; i<V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[0] = 0;
}

void printSolution() {
    printf("Vertex\tColor\n");
    for(int i=0; i<V; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
}

int minDistance(int dist[], int sptSet[]) {
    int min = INF, min_index;

    for(int v=0; v<V; v++) {
        if(sptSet[v] == 0 && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }

    return min_index;
}

void greedyColoring() {
    initDist();

    for(int i=0; i<V; i++) {
        int u = minDistance(dist, color);

        color[u] = i;

        for(int v=0; v<V; v++) {
            if(adj[u][v] && color[v] == -1) {
                dist[v] = dist[u] + 1;
            }
        }
    }
}

int main() {
    int graph[V][V] = { {0, 2, 0, 0, 0},
                        {2, 0, 3, 1, 0},
                        {0, 3, 0, 0, 4},
                        {0, 1, 0, 0, 2},
                        {0, 0, 4, 2, 0} };

    for(int i=0; i<V; i++) {
        for(int j=0; j<V; j++) {
            adj[i][j] = graph[i][j];
        }
    }

    greedyColoring();

    printSolution();

    return 0;
}