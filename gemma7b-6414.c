//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTS 100

typedef struct Vertex {
    int index;
    struct Vertex* next;
    int color;
} Vertex;

void insertVertex(Vertex** graph, int index) {
    Vertex* newNode = (Vertex*)malloc(sizeof(Vertex));
    newNode->index = index;
    newNode->next = NULL;
    newNode->color = 0;

    if (*graph == NULL) {
        *graph = newNode;
    } else {
        (*graph)->next = newNode;
    }
}

void colorVertex(Vertex* vertex, int color) {
    vertex->color = color;
}

int main() {
    Vertex** graph = NULL;

    insertVertex(&graph, 0);
    insertVertex(&graph, 1);
    insertVertex(&graph, 2);
    insertVertex(&graph, 3);
    insertVertex(&graph, 4);

    colorVertex(graph[0], 0);
    colorVertex(graph[1], 1);
    colorVertex(graph[2], 2);
    colorVertex(graph[3], 0);
    colorVertex(graph[4], 1);

    for (Vertex* vertex = graph[0]; vertex; vertex = vertex->next) {
        printf("Vertex %d has color %d\n", vertex->index, vertex->color);
    }

    return 0;
}