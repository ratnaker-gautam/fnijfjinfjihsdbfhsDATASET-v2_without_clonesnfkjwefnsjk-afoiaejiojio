//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

typedef struct {
    int id;
    int color;
} Node;

void init_graph(Node *graph, int n) {
    for (int i = 0; i < n; i++) {
        graph[i].id = i;
        graph[i].color = -1;
    }
}

void print_graph(Node *graph, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", graph[i].id);
    }
    printf("\n");
}

int is_valid_color(Node *graph, int n, int c, int node) {
    for (int i = 0; i < n; i++) {
        if (graph[i].color == c && i!= node) {
            return 0;
        }
    }
    return 1;
}

void color_graph(Node *graph, int n) {
    int colors[MAX_COLORS];
    init_colors(colors, MAX_COLORS);

    for (int i = 0; i < n; i++) {
        int c = 0;
        while (!is_valid_color(graph, n, c, i)) {
            c++;
        }
        graph[i].color = c;
    }
}

void init_colors(int *colors, int n) {
    for (int i = 0; i < n; i++) {
        colors[i] = -1;
    }
}

int main() {
    int n;
    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    Node *graph = (Node *)malloc(n * sizeof(Node));
    init_graph(graph, n);

    srand(time(NULL));
    color_graph(graph, n);

    printf("Initial Graph:\n");
    print_graph(graph, n);

    return 0;
}