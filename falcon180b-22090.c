//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NO_OF_VERTICES 9
#define NO_OF_COLORS 4

int graph[NO_OF_VERTICES][NO_OF_VERTICES] = {
    {0, 2, 0, 0},
    {2, 0, 1, 0},
    {0, 1, 0, 1},
    {0, 0, 1, 2},
    {0, 0, 0, 2},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}
};

void printGraph(int graph[][NO_OF_VERTICES]) {
    int i, j;
    for(i=0; i<NO_OF_VERTICES; i++) {
        for(j=0; j<NO_OF_VERTICES; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void generateRandomGraph(int graph[][NO_OF_VERTICES]) {
    int i, j;
    for(i=0; i<NO_OF_VERTICES; i++) {
        for(j=0; j<NO_OF_VERTICES; j++) {
            graph[i][j] = rand()%2;
        }
    }
}

int isSafe(int graph[][NO_OF_VERTICES], int v, int color) {
    int i;
    for(i=0; i<NO_OF_VERTICES; i++) {
        if(graph[v][i] && graph[i][v] && graph[i][v] == color) {
            return 0;
        }
    }
    return 1;
}

void colorGraph(int graph[][NO_OF_VERTICES], int v, int color) {
    int i;
    for(i=0; i<NO_OF_VERTICES; i++) {
        if(graph[v][i] && graph[i][v]) {
            graph[i][v] = color;
            graph[v][i] = color;
        }
    }
}

int colorGraphSynchronous(int graph[][NO_OF_VERTICES]) {
    int i, j, k;
    int colors[NO_OF_VERTICES];
    for(i=0; i<NO_OF_VERTICES; i++) {
        colors[i] = 0;
    }
    for(i=0; i<NO_OF_VERTICES; i++) {
        for(j=0; j<NO_OF_VERTICES; j++) {
            if(graph[i][j]) {
                if(isSafe(graph, i, 1)) {
                    colors[i] = 1;
                    colorGraph(graph, i, 1);
                } else if(isSafe(graph, i, 2)) {
                    colors[i] = 2;
                    colorGraph(graph, i, 2);
                } else if(isSafe(graph, i, 3)) {
                    colors[i] = 3;
                    colorGraph(graph, i, 3);
                }
            }
        }
    }
    return 1;
}

int main() {
    int i, j;
    int graph[NO_OF_VERTICES][NO_OF_VERTICES];
    srand(time(0));
    generateRandomGraph(graph);
    printf("Random Graph:\n");
    printGraph(graph);
    colorGraphSynchronous(graph);
    printf("\nColored Graph:\n");
    printGraph(graph);
    return 0;
}