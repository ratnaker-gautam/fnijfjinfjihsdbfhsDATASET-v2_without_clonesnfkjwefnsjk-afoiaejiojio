//Falcon-180B DATASET v1.0 Category: Memory management ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

// Node structure for linked list
typedef struct node {
    void *data;
    size_t size;
    struct node *next;
} Node;

// Linked list structure
Node *head = NULL;

// Function to initialize the linked list
void init() {
    head = NULL;
}

// Function to allocate memory
void *my_malloc(size_t size) {
    void *ptr = malloc(size);

    if (ptr == NULL) {
        fprintf(stderr, "Error: Out of memory\n");
        exit(1);
    }

    return ptr;
}

// Function to free memory
void my_free(void *ptr) {
    free(ptr);
}

// Function to add a node to the linked list
Node *add_node(void *data, size_t size) {
    Node *new_node = my_malloc(sizeof(Node));

    if (new_node == NULL) {
        fprintf(stderr, "Error: Out of memory\n");
        exit(1);
    }

    new_node->data = data;
    new_node->size = size;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        Node *temp = head;

        while (temp->next!= NULL) {
            temp = temp->next;
        }

        temp->next = new_node;
    }

    return new_node;
}

// Function to remove a node from the linked list
void remove_node(Node *node) {
    if (node == NULL) {
        return;
    }

    if (node == head) {
        head = node->next;
    } else {
        Node *temp = head;

        while (temp->next!= node) {
            temp = temp->next;
        }

        temp->next = node->next;
    }

    my_free(node->data);
    my_free(node);
}

// Function to print the linked list
void print_list() {
    Node *temp = head;

    while (temp!= NULL) {
        printf("Data: %p, Size: %zu\n", temp->data, temp->size);
        temp = temp->next;
    }
}

int main() {
    init();

    char *str1 = (char *)my_malloc(20);
    strcpy(str1, "Hello, world!");
    add_node(str1, 20);

    int *arr1 = (int *)my_malloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++) {
        arr1[i] = i;
    }
    add_node(arr1, 10 * sizeof(int));

    char *str2 = (char *)my_malloc(30);
    strcpy(str2, "This is a test string.");
    add_node(str2, 30);

    print_list();

    remove_node(head->next);

    print_list();

    return 0;
}