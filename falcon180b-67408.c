//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 6

int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];

void init_graph(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

int color_graph(int n) {
    int max_color = 0;
    for (int i = 0; i < n; i++) {
        int color = 0;
        while (1) {
            int count = 0;
            for (int j = 0; j < n; j++) {
                if (graph[i][j] && colors[j] == color) {
                    count++;
                }
            }
            if (count == 0) {
                break;
            }
            color++;
        }
        colors[i] = color;
        if (color > max_color) {
            max_color = color;
        }
    }
    return max_color;
}

int main() {
    int n = rand() % MAX_NODES + 1;
    srand(time(NULL));
    init_graph(n);
    int max_color = color_graph(n);
    printf("Graph colored with %d colors.\n", max_color);
    return 0;
}