//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in a linked list
typedef struct node {
    int data;
    struct node* next;
} node_t;

// Function to create a new node
node_t* new_node(int data) {
    node_t* node = (node_t*) malloc(sizeof(node_t));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to print the linked list
void print_list(node_t* head) {
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

// Function to allocate memory for a linked list
node_t* alloc_list(int size) {
    node_t* head = NULL;
    for (int i = 0; i < size; i++) {
        head = new_node(i);
        head->next = NULL;
    }
    return head;
}

int main() {
    // Allocate memory for a linked list of 5 nodes
    node_t* head = alloc_list(5);

    // Print the linked list
    print_list(head);

    // Free the memory allocated for the linked list
    free_list(head);

    return 0;
}

// Function to free the memory allocated for a linked list
void free_list(node_t* head) {
    while (head != NULL) {
        node_t* current = head;
        head = head->next;
        free(current);
    }
}