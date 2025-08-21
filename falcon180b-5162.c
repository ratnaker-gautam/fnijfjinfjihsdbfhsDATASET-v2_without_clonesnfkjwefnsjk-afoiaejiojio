//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 100

int graph[MAX_VERTICES][MAX_VERTICES] = {0};
int color[MAX_VERTICES] = {0};
int nvertices;
int ncolors = 0;

void init_graph() {
    int i, j;
    for (i = 0; i < MAX_VERTICES; i++) {
        for (j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = 0;
        }
    }
    printf("Enter the number of vertices: ");
    scanf("%d", &nvertices);
}

void read_graph() {
    int i, j;
    for (i = 0; i < nvertices; i++) {
        for (j = 0; j < nvertices; j++) {
            printf("Enter the adjacency between vertex %d and vertex %d: ", i, j);
            scanf("%d", &graph[i][j]);
        }
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < nvertices; i++) {
        for (j = 0; j < nvertices; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int is_safe(int v, int c) {
    int i;
    for (i = 0; i < nvertices; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

void color_graph(int v) {
    int i, c;
    for (i = 1; i <= MAX_COLORS; i++) {
        if (is_safe(v, i)) {
            color[v] = i;
            ncolors++;
            break;
        }
    }
    if (ncolors == MAX_COLORS) {
        printf("No more colors available!\n");
        exit(0);
    }
}

void backtrack(int v) {
    int i, c;
    for (i = 1; i <= MAX_COLORS; i++) {
        if (is_safe(v, i)) {
            color[v] = i;
            ncolors++;
            break;
        }
    }
    if (ncolors == MAX_COLORS) {
        printf("No more colors available!\n");
        exit(0);
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init_graph();
    read_graph();
    printf("Enter the starting vertex: ");
    scanf("%d", &i);
    printf("Enter the starting color: ");
    scanf("%d", &j);
    color[i] = j;
    ncolors++;
    color_graph(i);
    printf("The colored graph is:\n");
    print_graph();
    return 0;
}