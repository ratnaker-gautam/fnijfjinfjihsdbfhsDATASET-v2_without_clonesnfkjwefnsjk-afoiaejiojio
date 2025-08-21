//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTEX 1000
#define MAX_COLOR 100

int graph[MAX_VERTEX][MAX_VERTEX];
int n;
int color[MAX_VERTEX];
int K;

void initGraph() {
    int i, j;
    for (i = 0; i < MAX_VERTEX; i++) {
        for (j = 0; j < MAX_VERTEX; j++) {
            graph[i][j] = 0;
        }
    }
}

void readGraph() {
    int i, j;
    FILE *fp;
    fp = fopen("graph.txt", "r");
    fscanf(fp, "%d", &n);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            fscanf(fp, "%d", &graph[i][j]);
        }
    }
    fclose(fp);
}

void printGraph() {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void colorGraph() {
    int i, j, k, c;
    for (i = 0; i < n; i++) {
        color[i] = -1;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (graph[i][j] == 1 && color[i] == -1 && color[j] == -1) {
                c = 0;
                while (c < K && (color[i] == -1 || color[j] == -1)) {
                    color[i] = c;
                    color[j] = c;
                    c++;
                }
            }
        }
    }
}

void printColor() {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int main() {
    int i;
    initGraph();
    readGraph();
    printf("Graph: \n");
    printGraph();
    printf("Initial coloring: \n");
    K = 3;
    colorGraph();
    printColor();
    return 0;
}