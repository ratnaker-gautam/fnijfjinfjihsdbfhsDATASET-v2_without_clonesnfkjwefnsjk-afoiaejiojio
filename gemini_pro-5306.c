//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom linked list node
typedef struct node {
    int data;
    struct node *next;
} node;

// Define a custom linked list
typedef struct list {
    node *head;
    node *tail;
    int size;
} list;

// Create a new linked list
list *create_list() {
    list *new_list = (list *)malloc(sizeof(list));
    new_list->head = NULL;
    new_list->tail = NULL;
    new_list->size = 0;
    return new_list;
}

// Insert a new node at the head of the list
void insert_at_head(list *l, int data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = l->head;
    l->head = new_node;
    if (l->tail == NULL) {
        l->tail = new_node;
    }
    l->size++;
}

// Insert a new node at the tail of the list
void insert_at_tail(list *l, int data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = NULL;
    if (l->tail == NULL) {
        l->head = new_node;
        l->tail = new_node;
    } else {
        l->tail->next = new_node;
        l->tail = new_node;
    }
    l->size++;
}

// Delete the node at the head of the list
void delete_at_head(list *l) {
    if (l->head == NULL) {
        return;
    }
    node *temp = l->head;
    l->head = l->head->next;
    if (l->head == NULL) {
        l->tail = NULL;
    }
    free(temp);
    l->size--;
}

// Delete the node at the tail of the list
void delete_at_tail(list *l) {
    if (l->tail == NULL) {
        return;
    }
    node *temp = l->tail;
    if (l->head == l->tail) {
        l->head = NULL;
        l->tail = NULL;
    } else {
        node *current = l->head;
        while (current->next != l->tail) {
            current = current->next;
        }
        current->next = NULL;
        l->tail = current;
    }
    free(temp);
    l->size--;
}

// Print the list
void print_list(list *l) {
    node *current = l->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// Free the list
void free_list(list *l) {
    node *current = l->head;
    while (current != NULL) {
        node *temp = current;
        current = current->next;
        free(temp);
    }
    free(l);
}

int main() {
    // Create a new linked list
    list *l = create_list();

    // Insert some elements into the list
    insert_at_head(l, 1);
    insert_at_head(l, 2);
    insert_at_head(l, 3);
    insert_at_tail(l, 4);
    insert_at_tail(l, 5);
    insert_at_tail(l, 6);

    // Print the list
    printf("The original list: ");
    print_list(l);

    // Delete the node at the head of the list
    delete_at_head(l);

    // Delete the node at the tail of the list
    delete_at_tail(l);

    // Print the list
    printf("The list after deleting the first and last nodes: ");
    print_list(l);

    // Free the list
    free_list(l);

    return 0;
}