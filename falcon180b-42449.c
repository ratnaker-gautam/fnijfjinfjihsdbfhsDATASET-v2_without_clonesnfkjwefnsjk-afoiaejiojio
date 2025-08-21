//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 10
#define MAX_COLORS 4

int graph[MAX_VERTICES][MAX_VERTICES] = {{0,1,1,0},
                                            {1,0,1,1},
                                            {1,1,0,1},
                                            {0,1,1,0}};

int visited[MAX_VERTICES];
int color[MAX_VERTICES];

void init() {
    for(int i=0; i<MAX_VERTICES; i++) {
        visited[i] = 0;
        color[i] = -1;
    }
}

int isSafe(int v, int c, int visited[], int color[]) {
    for(int i=0; i<MAX_VERTICES; i++) {
        if(graph[v][i] == 1 && visited[i] == 1 && color[i] == c)
            return 0;
    }
    return 1;
}

void colorGraph(int v, int c, int visited[], int color[]) {
    visited[v] = 1;
    color[v] = c;
    for(int i=0; i<MAX_VERTICES; i++) {
        if(graph[v][i] == 1 && visited[i] == 0) {
            int newColor = -1;
            for(int j=0; j<MAX_COLORS; j++) {
                if(j!= c && isSafe(i, j, visited, color)) {
                    newColor = j;
                    break;
                }
            }
            if(newColor == -1)
                return;
            colorGraph(i, newColor, visited, color);
        }
    }
}

void printColor(int color[]) {
    for(int i=0; i<MAX_VERTICES; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int main() {
    init();
    colorGraph(0, 0, visited, color);
    printColor(color);
    return 0;
}