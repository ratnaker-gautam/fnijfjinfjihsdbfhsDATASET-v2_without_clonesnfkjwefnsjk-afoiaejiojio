//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 9
#define MAX_COLOR 6

int graph[V][V] = {{0, 1, 0, 0, 0, 0, 0, 0, 0}, {1, 0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 1, 0, 0, 0, 0, 0}, {0, 0, 1, 0, 1, 0, 0, 0, 0}, {0, 0, 0, 1, 0, 1, 0, 0, 0}, {0, 0, 0, 0, 1, 0, 1, 0, 0}, {0, 0, 0, 0, 0, 1, 0, 1, 0}, {0, 0, 0, 0, 0, 0, 1, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 1, 1}};

int color[V] = {0, 0, 0, 0, 0, 0, 0, 0, 0};

bool is_safe(int v, int c, int i) {
    int j;
    for(j=0; j<V; j++) {
        if(graph[v][j] && color[j] == c) {
            return false;
        }
    }
    for(j=0; j<V; j++) {
        if(graph[i][j] && color[j] == c) {
            return false;
        }
    }
    return true;
}

bool graph_coloring(int v, int i) {
    int c;
    for(c=1; c<=MAX_COLOR; c++) {
        if(is_safe(v, c, i)) {
            color[v] = c;
            if(graph_coloring(v+1, i)) {
                return true;
            }
            color[v] = 0;
        }
    }
    return false;
}

int main() {
    int i, j;
    printf("Graph Coloring Problem\n");
    printf("-----------------------\n");
    printf("Adjacency Matrix:\n");
    for(i=0; i<V; i++) {
        for(j=0; j<V; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    if(graph_coloring(0, 0)) {
        printf("Graph is colorable.\n");
        for(i=0; i<V; i++) {
            printf("Vertex %d is colored with %d\n", i, color[i]);
        }
    } else {
        printf("Graph is not colorable.\n");
    }
    return 0;
}