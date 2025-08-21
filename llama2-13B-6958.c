//LLAMA2-13B DATASET v1.0 Category: Graph representation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRAPH_MAX_NODES 100
#define GRAPH_MAX_EDGES 500

typedef struct node {
    int data;
    struct node* next;
} Node;

typedef struct edge {
    int source;
    int destination;
    struct edge* next;
} Edge;

Node* graph[GRAPH_MAX_NODES];
Edge* edges[GRAPH_MAX_EDGES];

void init_graph() {
    int i, j;

    for (i = 0; i < GRAPH_MAX_NODES; i++) {
        graph[i] = NULL;
    }

    for (i = 0; i < GRAPH_MAX_EDGES; i++) {
        edges[i] = NULL;
    }

    for (i = 0; i < 10; i++) {
        int random_node = rand() % GRAPH_MAX_NODES;
        int random_edge = rand() % GRAPH_MAX_EDGES;

        if (random_node < GRAPH_MAX_NODES && random_edge < GRAPH_MAX_EDGES) {
            Edge* new_edge = (Edge*) malloc(sizeof(Edge));
            new_edge->source = random_node;
            new_edge->destination = random_edge;
            new_edge->next = edges[random_edge];
            edges[random_edge] = new_edge;

            Node* new_node = (Node*) malloc(sizeof(Node));
            new_node->data = i;
            new_node->next = graph[random_node];
            graph[random_node] = new_node;
        }
    }
}

void traverse_graph() {
    Node* current = graph[0];

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

int main() {
    init_graph();
    traverse_graph();
    return 0;
}