//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a node in a linked list
struct Node {
    int data;
    struct Node* next;
};

// Function to allocate memory for a node
struct Node* alloc_node(int data) {
    struct Node* node = malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to deallocate memory for a node
void free_node(struct Node* node) {
    free(node);
}

// Function to create a linked list of integers
struct Node* create_list(int* array, int size) {
    struct Node* head = NULL;
    for (int i = 0; i < size; i++) {
        head = alloc_node(array[i]);
        head->next = create_list(array + i + 1, size - i - 1);
    }
    return head;
}

// Example usage of the linked list
int main() {
    int* array = {1, 2, 3, 4, 5};
    struct Node* list = create_list(array, 5);

    // Traverse the linked list and print each element
    struct Node* current = list;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");

    // Free the memory allocated for the linked list
    free_list(list);
    return 0;
}

// Function to free the memory allocated for the linked list
void free_list(struct Node* list) {
    while (list != NULL) {
        struct Node* next = list->next;
        free_node(list);
        list = next;
    }
}