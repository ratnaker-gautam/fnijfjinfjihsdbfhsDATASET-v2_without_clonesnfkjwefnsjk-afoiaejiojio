//LLAMA2-13B DATASET v1.0 Category: Graph representation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the graph structure
typedef struct node {
    int data; // the data stored in the node
    struct node* next; // the next node in the list
} Node;

// Define the graph functions
Node* create_node(int data) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void add_node(Node** head_ref, int data) {
    Node* new_node = create_node(data);
    new_node->next = *head_ref;
    *head_ref = new_node;
}

void print_graph(Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("\n");
}

// Define the graph
int main() {
    Node* head = NULL;

    // Add some nodes to the graph
    add_node(&head, 1);
    add_node(&head, 2);
    add_node(&head, 3);
    add_node(&head, 4);
    add_node(&head, 5);

    // Print the graph
    print_graph(head);

    // Add some edges to the graph
    add_edge(head, 1, 2);
    add_edge(head, 2, 3);
    add_edge(head, 3, 4);
    add_edge(head, 4, 5);

    // Print the graph again
    print_graph(head);

    return 0;
}

// Define the edge structure
typedef struct edge {
    int from; // the node the edge starts from
    int to; // the node the edge ends at
} Edge;

// Define the edge functions
void add_edge(Node** head_ref, int from, int to) {
    Node* from_node = *head_ref;
    while (from_node != NULL && from_node->data != from) {
        from_node = from_node->next;
    }
    if (from_node == NULL) {
        printf("Oops, cannot find node %d\n", from);
        return;
    }
    Node* to_node = from_node->next;
    from_node->next = to_node->next;
    to_node->next = from_node;
}