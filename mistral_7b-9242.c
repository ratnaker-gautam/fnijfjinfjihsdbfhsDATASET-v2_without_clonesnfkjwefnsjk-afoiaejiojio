//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 10
#define MIN_COLOR 0
#define MAX_COLOR 5

int graph[MAX_VERTICES][MAX_VERTICES];
int n, colors[MAX_VERTICES];
int source, dest;

void print_graph() {
    int i, j;
    printf("Adjacency Matrix:\n");
    for (i = 0; i < n; i++) {
        printf("\nVertice %d: ", i);
        for (j = 0; j < n; j++)
            printf("%d ", graph[i][j]);
    }
}

int safe_to_color(int vertex, int color) {
    int i;
    for (i = 0; i < n; i++)
        if (graph[vertex][i] != 0 && colors[i] == color)
            return 0;
    return 1;
}

void graph_coloring(int vertex, int color) {
    int i;

    if (vertex >= n) {
        print_colors();
        return;
    }

    for (color = MIN_COLOR; color <= MAX_COLOR; color++) {
        if (safe_to_color(vertex, color)) {
            colors[vertex] = color;
            graph_coloring(vertex + 1, 0);
            break;
        }
    }

    if (color > MAX_COLOR) {
        printf("\nGraph cannot be colored with given colors.\n");
        return;
    }
}

void print_colors() {
    int i;
    printf("\nColors assigned to vertices:\n");
    for (i = 0; i < n; i++)
        printf("Vertice %d: Color %d\n", i, colors[i]);
}

void input_graph() {
    int i, j, weight;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &weight);
            if (weight > 0)
                graph[i][j] = j;
        }
    }

    printf("Enter source and destination vertices: ");
    scanf("%d %d", &source, &dest);
}

int main() {
    input_graph();

    if (colors[source] == -1 || colors[dest] == -1) {
        printf("Graph cannot be colored properly.\n");
        return 1;
    }

    graph_coloring(0, 0);

    return 0;
}