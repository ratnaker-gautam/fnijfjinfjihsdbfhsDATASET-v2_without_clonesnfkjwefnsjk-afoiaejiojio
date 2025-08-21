//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 10
#define MAX_ITER 100

int graph[MAX_NODES][MAX_NODES] = { 0 };
int n;
int m;
int colors[MAX_NODES];

void init(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
        colors[i] = 0;
    }
}

void read_graph(int n) {
    FILE *fp;
    fp = fopen("graph.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(fp, "%d", &graph[i][j]);
        }
    }
    fclose(fp);
}

void print_graph(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int color_neighbors(int node, int color, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (graph[node][i] == 1) {
            for (int j = 0; j < MAX_COLORS; j++) {
                if (colors[i] == j) {
                    count++;
                }
            }
        }
    }
    return count;
}

void backtrack(int node, int color, int n) {
    if (node == n) {
        return;
    }
    colors[node] = color;
    for (int i = 0; i < n; i++) {
        if (graph[node][i] == 1 && colors[i] == 0) {
            int k = 0;
            for (int j = 0; j < MAX_COLORS; j++) {
                if (colors[i] == j) {
                    k++;
                }
            }
            if (k == 0) {
                colors[i] = color;
                backtrack(i, color, n);
            }
        }
    }
}

void color_graph(int n) {
    srand(time(NULL));
    int color = rand() % MAX_COLORS;
    backtrack(0, color, n);
}

void main() {
    printf("Enter the number of nodes: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);
    init(n);
    read_graph(n);
    color_graph(n);
    printf("The graph is colored with %d colors.\n", colors[0]);
    print_graph(n);
}