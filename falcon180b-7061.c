//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 10

typedef struct {
    int node;
    int color;
} NodeColor;

NodeColor graph[MAX_NODES];
int num_nodes;
int num_colors;

void init_graph(int n) {
    num_nodes = n;
    num_colors = 0;
    for (int i = 0; i < n; i++) {
        graph[i].node = i;
        graph[i].color = -1;
    }
}

void add_edge(int u, int v) {
    graph[u].color = -1;
    graph[v].color = -1;
}

int color_graph(int start_node) {
    int colors[MAX_COLORS];
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i] = -1;
    }

    colors[0] = start_node;
    num_colors++;

    for (int i = 1; i < num_nodes; i++) {
        int curr_node = -1;
        for (int j = 0; j < num_colors; j++) {
            if (graph[colors[j]].color == -1) {
                curr_node = colors[j];
                break;
            }
        }
        if (curr_node == -1) {
            return -1;
        }
        graph[curr_node].color = i;
        colors[num_colors] = curr_node;
        num_colors++;
    }

    return num_colors;
}

void print_graph(int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", graph[i].node);
    }
    printf("\n");
}

int main() {
    int n;

    srand(time(NULL));
    n = rand() % MAX_NODES + 1;
    init_graph(n);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            add_edge(i, j);
        }
    }

    int num_colors = color_graph(0);
    printf("Number of colors used: %d\n", num_colors);
    print_graph(n);

    return 0;
}