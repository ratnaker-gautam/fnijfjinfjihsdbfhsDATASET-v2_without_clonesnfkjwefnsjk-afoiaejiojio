//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 10

int graph[MAX_VERTICES][MAX_VERTICES]; // adjacency matrix
int color[MAX_VERTICES]; // vertex colors

void init_graph() {
    int i, j, count;
    for(i = 0; i < MAX_VERTICES; i++) {
        for(j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = rand() % 2; // set edges randomly
        }
    }
}

void init_colors() {
    int i;
    for(i = 0; i < MAX_VERTICES; i++) {
        color[i] = rand() % MAX_COLORS; // assign random colors
    }
}

int is_valid_color(int v, int c) {
    int i, j;
    for(i = 0; i < MAX_VERTICES; i++) {
        if(graph[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

void color_graph() {
    int i, j, count = 0;
    while(count < MAX_VERTICES) {
        int v = rand() % MAX_VERTICES;
        int c = rand() % MAX_COLORS;
        if(is_valid_color(v, c)) {
            color[v] = c;
            count++;
        }
    }
}

void print_graph() {
    int i, j;
    for(i = 0; i < MAX_VERTICES; i++) {
        for(j = 0; j < MAX_VERTICES; j++) {
            if(graph[i][j]) {
                printf("%d -- %d\n", i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_graph();
    init_colors();
    color_graph();
    print_graph();
    return 0;
}