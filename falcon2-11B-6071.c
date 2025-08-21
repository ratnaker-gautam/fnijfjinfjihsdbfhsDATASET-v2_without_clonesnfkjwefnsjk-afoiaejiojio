//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_COLOURS 5

typedef struct node {
    int color;
    struct node *next;
} node;

node *create_node() {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->color = -1;
    new_node->next = NULL;
    return new_node;
}

void free_node(node *node) {
    free(node);
}

void print_graph(node *head) {
    node *current = head;
    while (current!= NULL) {
        printf("%d ", current->color);
        current = current->next;
    }
    printf("\n");
}

void dfs(node *head, int color, int *colors) {
    if (head == NULL) {
        return;
    }
    if (colors[head->color]!= -1) {
        return;
    }
    colors[head->color] = 1;
    print_graph(head);
    dfs(head->next, color + 1, colors);
}

int main() {
    node *head = create_node();
    node *tail = create_node();
    head->color = 0;
    tail->color = 0;
    tail->next = head;
    head->next = NULL;

    // Add some nodes to the graph
    head->next = create_node();
    head->next->color = 1;
    head->next->next = create_node();
    head->next->next->color = 2;
    head->next->next->next = create_node();
    head->next->next->next->color = 3;
    head->next->next->next->next = create_node();
    head->next->next->next->next->color = 4;
    head->next->next->next->next->next = create_node();
    head->next->next->next->next->next->color = 5;

    head->next->next->next->next->next->next = create_node();
    head->next->next->next->next->next->next->color = 1;
    head->next->next->next->next->next->next->next = create_node();
    head->next->next->next->next->next->next->next->color = 2;
    head->next->next->next->next->next->next->next->next = create_node();
    head->next->next->next->next->next->next->next->next->color = 3;
    head->next->next->next->next->next->next->next->next->next = create_node();
    head->next->next->next->next->next->next->next->next->next->color = 4;
    head->next->next->next->next->next->next->next->next->next->next = create_node();
    head->next->next->next->next->next->next->next->next->next->next->color = 5;

    int colors[MAX_COLOURS] = {-1};
    dfs(head, 0, colors);

    // Print the colored graph
    print_graph(head);

    free_node(head);
    free_node(tail);
    return 0;
}