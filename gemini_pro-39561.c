//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Define a custom memory allocator that tracks allocations and deallocations
typedef struct {
    size_t size;
    void *ptr;
    struct node *next;
} node;

// Head of the linked list of allocated blocks
node *head = NULL;

// Allocate memory using our custom allocator
void *my_malloc(size_t size) {
    // Allocate memory from the system
    void *ptr = malloc(size);
    if (ptr == NULL) {
        return NULL;
    }

    // Create a new node and add it to the linked list
    node *new_node = malloc(sizeof(node));
    if (new_node == NULL) {
        free(ptr);
        return NULL;
    }
    new_node->size = size;
    new_node->ptr = ptr;
    new_node->next = head;
    head = new_node;

    // Return the pointer to the allocated memory
    return ptr;
}

// Deallocate memory using our custom allocator
void my_free(void *ptr) {
    // Find the node in the linked list that corresponds to the given pointer
    node *current = head;
    node *previous = NULL;
    while (current != NULL && current->ptr != ptr) {
        previous = current;
        current = current->next;
    }

    // If the node was not found, return
    if (current == NULL) {
        return;
    }

    // Remove the node from the linked list
    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    // Free the memory for the node and the allocated block
    free(current->ptr);
    free(current);
}

// Print the contents of the linked list of allocated blocks
void print_list() {
    node *current = head;
    while (current != NULL) {
        printf("Block: %p, Size: %zu\n", current->ptr, current->size);
        current = current->next;
    }
}

// Main function
int main() {
    // Allocate some memory using our custom allocator
    void *ptr1 = my_malloc(100);
    void *ptr2 = my_malloc(200);
    void *ptr3 = my_malloc(300);

    // Print the contents of the linked list of allocated blocks
    print_list();

    // Deallocate some memory using our custom allocator
    my_free(ptr2);
    my_free(ptr3);

    // Print the contents of the linked list of allocated blocks
    print_list();

    // Free the remaining memory
    my_free(ptr1);

    return 0;
}