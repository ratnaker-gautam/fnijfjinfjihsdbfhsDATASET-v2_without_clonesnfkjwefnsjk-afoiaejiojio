//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char* data;
    struct node* next;
} Node;

typedef struct graph {
    Node* nodes;
    int num_nodes;
} Graph;

void insert_node(Graph* g, char* data) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = g->nodes;
    g->nodes = new_node;
    g->num_nodes++;
}

void remove_node(Graph* g, char* data) {
    Node* current = g->nodes;
    Node* prev = NULL;

    while (current!= NULL && strcmp(current->data, data)!= 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL)
        return;

    if (prev == NULL)
        g->nodes = current->next;
    else
        prev->next = current->next;

    free(current);
    g->num_nodes--;
}

void print_nodes(Graph* g) {
    Node* current = g->nodes;

    while (current!= NULL) {
        printf("%s -> ", current->data);
        current = current->next;
    }
    printf("null\n");
}

int main() {
    Graph* g = (Graph*) malloc(sizeof(Graph));
    insert_node(g, "A");
    insert_node(g, "B");
    insert_node(g, "C");
    insert_node(g, "D");

    print_nodes(g);

    remove_node(g, "C");
    print_nodes(g);

    remove_node(g, "B");
    print_nodes(g);

    return 0;
}