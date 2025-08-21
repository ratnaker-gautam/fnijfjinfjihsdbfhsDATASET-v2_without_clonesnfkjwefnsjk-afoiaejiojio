//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_V 100
#define MAX_COLOR 6

int graph[MAX_V][MAX_V];
int color[MAX_V];
int n;

void init() {
    int i, j;
    for (i = 0; i < MAX_V; i++) {
        for (j = 0; j < MAX_V; j++) {
            graph[i][j] = 0;
        }
    }
}

void create_graph() {
    int i, j, k, u, v, x, y;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    printf("Enter the edges: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &k);
        for (j = 0; j < k; j++) {
            scanf("%d", &x);
            graph[i][x] = 1;
            graph[x][i] = 1;
        }
    }
}

int is_safe(int v, int c) {
    int i, j;
    for (i = 0; i < n; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return 0;
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (graph[i][j] == 1 && graph[i][v] == 1 && color[j] == c) {
                return 0;
            }
        }
    }
    return 1;
}

void color_graph() {
    int i, j;
    for (i = 0; i < n; i++) {
        color[i] = rand() % MAX_COLOR;
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();
    create_graph();
    color_graph();
    printf("Graph:\n");
    print_graph();
    printf("Colored Graph:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
    return 0;
}