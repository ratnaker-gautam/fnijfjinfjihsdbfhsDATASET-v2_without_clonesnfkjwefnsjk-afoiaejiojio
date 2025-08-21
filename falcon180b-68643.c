//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX 1000
#define MAX_EDGE 5000

typedef struct {
    int vertex;
    int weight;
} Edge;

typedef struct {
    int num_vertex;
    int num_edge;
    Edge edges[MAX_EDGE];
} Graph;

void add_edge(Graph* graph, int from, int to, int weight) {
    Edge edge = {from, to, weight};
    graph->edges[graph->num_edge++] = edge;
}

int main() {
    int num_vertex, num_edge, from, to, weight;
    char name[MAX_VERTEX][50];
    Graph graph = {0, 0};

    printf("Enter the number of vertices: ");
    scanf("%d", &num_vertex);

    printf("Enter the vertices' names:\n");
    for (int i = 0; i < num_vertex; i++) {
        scanf(" %s", name[i]);
    }

    printf("Enter the number of edges: ");
    scanf("%d", &num_edge);

    printf("Enter the edges' details:\n");
    for (int i = 0; i < num_edge; i++) {
        scanf(" %d %d %d", &from, &to, &weight);
        add_edge(&graph, from, to, weight);
    }

    printf("The graph is:\n");
    for (int i = 0; i < num_vertex; i++) {
        printf("%s [label=\"%d\"]\n", name[i], i);
    }

    for (int i = 0; i < num_edge; i++) {
        Edge edge = graph.edges[i];
        printf("%d -- %d [label=\"%d\"];\n", edge.vertex, edge.vertex + 1, edge.weight);
    }

    return 0;
}