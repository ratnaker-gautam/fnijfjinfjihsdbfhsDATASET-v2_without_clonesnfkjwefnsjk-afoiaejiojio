//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct node {
    int value;
    struct node *next;
} node;

typedef struct graph {
    int vertices;
    node *head;
} graph;

void initGraph(graph *g) {
    g->vertices = 0;
    g->head = NULL;
}

bool addEdge(graph *g, int v, int w) {
    if (g->vertices == 0) {
        g->head = (node *)malloc(sizeof(node));
        g->head->value = v;
        g->head->next = NULL;
        g->vertices++;
    } else if (g->vertices == 1) {
        g->head = (node *)malloc(sizeof(node));
        g->head->value = w;
        g->head->next = NULL;
        g->vertices++;
    } else {
        node *temp = g->head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = (node *)malloc(sizeof(node));
        temp->next->value = w;
        temp->next->next = NULL;
        g->vertices++;
    }
    return true;
}

void printGraph(graph *g) {
    node *temp = g->head;
    printf("Vertices: %d\n", g->vertices);
    while (temp!= NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    graph g;
    initGraph(&g);
    addEdge(&g, 1, 2);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);
    addEdge(&g, 4, 5);
    printGraph(&g);
    return 0;
}