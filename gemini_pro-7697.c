//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct node {
    int data;
    struct node *next;
} node;

typedef struct graph {
    int num_vertices;
    struct node *adj_list[MAX_SIZE];
} graph;

void create_graph(graph *g, int num_vertices) {
    g->num_vertices = num_vertices;
    for (int i = 0; i < num_vertices; i++) {
        g->adj_list[i] = NULL;
    }
}

void add_edge(graph *g, int src, int dest) {
    node *new_node = malloc(sizeof(node));
    new_node->data = dest;
    new_node->next = g->adj_list[src];
    g->adj_list[src] = new_node;
}

void print_graph(graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        node *current = g->adj_list[i];
        printf("%d: ", i);
        while (current != NULL) {
            printf("%d ", current->data);
            current = current->next;
        }
        printf("\n");
    }
}

int main() {
    graph g;
    create_graph(&g, 5);
    add_edge(&g, 0, 1);
    add_edge(&g, 0, 2);
    add_edge(&g, 1, 2);
    add_edge(&g, 1, 3);
    add_edge(&g, 2, 3);
    add_edge(&g, 2, 4);
    add_edge(&g, 3, 4);
    print_graph(&g);
    return 0;
}