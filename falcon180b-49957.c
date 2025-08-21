//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define N 3
#define C 3

int graph[V][V];
int color[V];
int min_color = 1;

void create_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[1][2] = 1;
    graph[2][0] = 1;
    graph[2][1] = 1;
    graph[2][2] = 1;
}

void print_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

void print_color(int c) {
    printf("Color: %d\n", c);
}

void backtrack(int v, int k) {
    int i;
    for (i = 1; i <= C; i++) {
        if (color[v]!= i && color[k]!= i) {
            color[v] = i;
            if (k == -1) {
                print_color(color[v]);
            } else {
                backtrack(k, v);
            }
        }
    }
}

void color_graph() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < V; i++) {
        color[i] = rand() % C + 1;
    }
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1 && color[i] == color[j]) {
                backtrack(i, j);
            }
        }
    }
}

int main() {
    int i, j;
    create_graph();
    printf("Adjacency matrix:\n");
    print_graph();
    printf("\n");
    color_graph();
    return 0;
}