//Gemma-7B DATASET v1.0 Category: Data structures visualization ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

struct Graph {
    int numVertices;
    Node** adjacencyList;
};

void insertVertex(struct Graph* graph, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (graph->adjacencyList == NULL) {
        graph->adjacencyList = (Node**)malloc(sizeof(Node*) * graph->numVertices);
    }

    graph->adjacencyList[data] = newNode;
}

void traverseGraph(struct Graph* graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        Node* current = graph->adjacencyList[i];
        while (current) {
            printf("%d ", current->data);
            current = current->next;
        }
        printf("\n");
    }
}

int main() {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->numVertices = 5;
    graph->adjacencyList = NULL;

    insertVertex(graph, 0);
    insertVertex(graph, 1);
    insertVertex(graph, 2);
    insertVertex(graph, 3);
    insertVertex(graph, 4);

    traverseGraph(graph);

    return 0;
}