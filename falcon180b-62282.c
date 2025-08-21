//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

#define VERTEX_COUNT 1000
#define EDGE_COUNT 5000
#define MAX_COLOR 6

int graph[VERTEX_COUNT][VERTEX_COUNT] = {0};
int color[VERTEX_COUNT] = {0};
int vertex_count = 0;
int edge_count = 0;

void add_vertex() {
    vertex_count++;
    for (int i = 0; i < vertex_count; i++) {
        graph[i][vertex_count - 1] = 0;
        graph[vertex_count - 1][i] = 0;
    }
}

void add_edge(int v1, int v2) {
    edge_count++;
    graph[v1][v2] = 1;
    graph[v2][v1] = 1;
}

int check_color(int v, int c) {
    for (int i = 0; i < vertex_count; i++) {
        if (color[i] == c && graph[i][v] == 1) {
            return 0;
        }
    }
    return 1;
}

void color_graph() {
    int colors[MAX_COLOR] = {0};
    time_t seed = time(NULL);
    srand(seed);
    for (int i = 0; i < MAX_COLOR; i++) {
        colors[i] = rand() % MAX_COLOR;
    }
    for (int i = 0; i < vertex_count; i++) {
        color[i] = colors[rand() % MAX_COLOR];
    }
}

void print_graph() {
    for (int i = 0; i < vertex_count; i++) {
        for (int j = 0; j < vertex_count; j++) {
            if (graph[i][j] == 1) {
                printf("%d ", color[i]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < VERTEX_COUNT; i++) {
        add_vertex();
    }
    for (int i = 0; i < EDGE_COUNT; i++) {
        int v1 = rand() % VERTEX_COUNT;
        int v2 = rand() % VERTEX_COUNT;
        while (graph[v1][v2] == 1 || graph[v2][v1] == 1) {
            v2 = rand() % VERTEX_COUNT;
        }
        add_edge(v1, v2);
    }
    color_graph();
    print_graph();
    return 0;
}