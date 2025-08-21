//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_VERTICES 100

typedef struct {
    int vertex;
    struct adj_list *next;
} edge;

typedef struct {
    int v;
    edge *e[MAX_VERTICES];
} graph;

void add_edge(graph *g, int src, int dest) {
    edge *new_edge = (edge *)malloc(sizeof(edge));
    new_edge->vertex = dest;
    new_edge->next = g->e[src];
    g->e[src] = new_edge;
}

void print_graph(graph *g, int src) {
    edge *current = g->e[src];
    printf("Vertex %d is connected to: ", src);
    while (current != NULL) {
        printf(" %d ", current->vertex);
        current = current->next;
    }
    printf("\n");
}

int main() {
    graph g;
    int n, m, i, src;

    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);

    memset(&g, 0, sizeof(graph));

    for (i = 0; i < m; i++) {
        int src, dest;
        printf("Enter source and destination of edge %d: ", i + 1);
        scanf("%d%d", &src, &dest);
        add_edge(&g, src, dest);
        add_edge(&g, dest, src); // Adding undirected graph
    }

    printf("Enter a vertex to print its connections: ");
    scanf("%d", &src);
    print_graph(&g, src);

    return 0;
}